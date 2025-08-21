//GEMINI-pro DATASET v1.0 Category: Mailing list manager ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EMAILS 100

typedef struct email {
  char *sender;
  char *recipient;
  char *subject;
  char *body;
} email;

typedef struct mailing_list {
  char *name;
  int num_emails;
  email *emails[MAX_EMAILS];
} mailing_list;

mailing_list *create_mailing_list(char *name) {
  mailing_list *ml;

  ml = malloc(sizeof(mailing_list));
  if (ml == NULL) {
    return NULL;
  }

  ml->name = strdup(name);
  if (ml->name == NULL) {
    free(ml);
    return NULL;
  }

  ml->num_emails = 0;

  return ml;
}

void free_mailing_list(mailing_list *ml) {
  int i;

  for (i = 0; i < ml->num_emails; i++) {
    free(ml->emails[i]->sender);
    free(ml->emails[i]->recipient);
    free(ml->emails[i]->subject);
    free(ml->emails[i]->body);
    free(ml->emails[i]);
  }

  free(ml->name);
  free(ml);
}

int add_email(mailing_list *ml, email *e) {
  if (ml->num_emails == MAX_EMAILS) {
    return -1;
  }

  ml->emails[ml->num_emails] = e;
  ml->num_emails++;

  return 0;
}

email *create_email(char *sender, char *recipient, char *subject, char *body) {
  email *e;

  e = malloc(sizeof(email));
  if (e == NULL) {
    return NULL;
  }

  e->sender = strdup(sender);
  if (e->sender == NULL) {
    free(e);
    return NULL;
  }

  e->recipient = strdup(recipient);
  if (e->recipient == NULL) {
    free(e->sender);
    free(e);
    return NULL;
  }

  e->subject = strdup(subject);
  if (e->subject == NULL) {
    free(e->sender);
    free(e->recipient);
    free(e);
    return NULL;
  }

  e->body = strdup(body);
  if (e->body == NULL) {
    free(e->sender);
    free(e->recipient);
    free(e->subject);
    free(e);
    return NULL;
  }

  return e;
}

void free_email(email *e) {
  free(e->sender);
  free(e->recipient);
  free(e->subject);
  free(e->body);
  free(e);
}

int main() {
  mailing_list *ml;
  email *e;

  ml = create_mailing_list("test");
  if (ml == NULL) {
    fprintf(stderr, "Error creating mailing list\n");
    return 1;
  }

  e = create_email("sender@example.com", "recipient@example.com", "Test email", "This is a test email");
  if (e == NULL) {
    fprintf(stderr, "Error creating email\n");
    free_mailing_list(ml);
    return 1;
  }

  if (add_email(ml, e) != 0) {
    fprintf(stderr, "Error adding email to mailing list\n");
    free_email(e);
    free_mailing_list(ml);
    return 1;
  }

  free_email(e);
  free_mailing_list(ml);

  return 0;
}