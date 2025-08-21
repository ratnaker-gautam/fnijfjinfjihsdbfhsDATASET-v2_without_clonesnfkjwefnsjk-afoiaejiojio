//GEMINI-pro DATASET v1.0 Category: Mailing list manager ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINES 100
#define MAX_LINE_LENGTH 100
#define MAX_SUBSCRIBERS 100

typedef struct {
  char name[MAX_LINE_LENGTH];
  char email[MAX_LINE_LENGTH];
} subscriber;

typedef struct {
  char subject[MAX_LINE_LENGTH];
  char body[MAX_LINE_LENGTH];
} message;

typedef struct {
  subscriber subscribers[MAX_SUBSCRIBERS];
  int num_subscribers;
  message messages[MAX_LINES];
  int num_messages;
} mailing_list;

void add_subscriber(mailing_list *list, const char *name, const char *email) {
  if (list->num_subscribers >= MAX_SUBSCRIBERS) {
    printf("Error: mailing list full\n");
    return;
  }

  strcpy(list->subscribers[list->num_subscribers].name, name);
  strcpy(list->subscribers[list->num_subscribers].email, email);
  list->num_subscribers++;
}

void remove_subscriber(mailing_list *list, const char *email) {
  int i;

  for (i = 0; i < list->num_subscribers; i++) {
    if (strcmp(list->subscribers[i].email, email) == 0) {
      break;
    }
  }

  if (i == list->num_subscribers) {
    printf("Error: subscriber not found\n");
    return;
  }

  for (; i < list->num_subscribers - 1; i++) {
    list->subscribers[i] = list->subscribers[i + 1];
  }

  list->num_subscribers--;
}

void send_message(mailing_list *list, const char *subject, const char *body) {
  if (list->num_messages >= MAX_LINES) {
    printf("Error: mailing list full\n");
    return;
  }

  strcpy(list->messages[list->num_messages].subject, subject);
  strcpy(list->messages[list->num_messages].body, body);
  list->num_messages++;

  for (int i = 0; i < list->num_subscribers; i++) {
    printf("To: %s <%s>\n", list->subscribers[i].name, list->subscribers[i].email);
    printf("Subject: %s\n", subject);
    printf("Body: %s\n", body);
    printf("\n");
  }
}

void print_subscribers(mailing_list *list) {
  for (int i = 0; i < list->num_subscribers; i++) {
    printf("%s <%s>\n", list->subscribers[i].name, list->subscribers[i].email);
  }
}

void print_messages(mailing_list *list) {
  for (int i = 0; i < list->num_messages; i++) {
    printf("Subject: %s\n", list->messages[i].subject);
    printf("Body: %s\n", list->messages[i].body);
    printf("\n");
  }
}

int main() {
  mailing_list list;
  char input[MAX_LINE_LENGTH];
  char *command;
  char *arg1;
  char *arg2;

  list.num_subscribers = 0;
  list.num_messages = 0;

  while (1) {
    printf("> ");
    fgets(input, MAX_LINE_LENGTH, stdin);

    command = strtok(input, " ");
    arg1 = strtok(NULL, " ");
    arg2 = strtok(NULL, " ");

    if (strcmp(command, "add") == 0) {
      add_subscriber(&list, arg1, arg2);
    } else if (strcmp(command, "remove") == 0) {
      remove_subscriber(&list, arg1);
    } else if (strcmp(command, "send") == 0) {
      send_message(&list, arg1, arg2);
    } else if (strcmp(command, "subscribers") == 0) {
      print_subscribers(&list);
    } else if (strcmp(command, "messages") == 0) {
      print_messages(&list);
    } else if (strcmp(command, "exit") == 0) {
      break;
    } else {
      printf("Error: unknown command\n");
    }
  }

  return 0;
}