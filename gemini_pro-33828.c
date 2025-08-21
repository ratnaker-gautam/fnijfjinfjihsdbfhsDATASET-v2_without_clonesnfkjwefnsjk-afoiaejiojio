//GEMINI-pro DATASET v1.0 Category: Appointment Scheduler ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct appointment {
  char *title;
  char *description;
  int start_hour;
  int start_minute;
  int end_hour;
  int end_minute;
} appointment;

typedef struct node {
  appointment *data;
  struct node *next;
} node;

typedef struct list {
  node *head;
  node *tail;
} list;

void list_insert(list *l, appointment *a) {
  node *new_node = malloc(sizeof(node));
  new_node->data = a;
  new_node->next = NULL;

  if (l->head == NULL) {
    l->head = new_node;
    l->tail = new_node;
  } else {
    l->tail->next = new_node;
    l->tail = new_node;
  }
}

void list_print(list *l) {
  node *current = l->head;

  while (current != NULL) {
    printf("Title: %s\n", current->data->title);
    printf("Description: %s\n", current->data->description);
    printf("Start time: %02d:%02d\n", current->data->start_hour, current->data->start_minute);
    printf("End time: %02d:%02d\n\n", current->data->end_hour, current->data->end_minute);
    current = current->next;
  }
}

int main() {
  list *l = malloc(sizeof(list));
  l->head = NULL;
  l->tail = NULL;

  appointment *a1 = malloc(sizeof(appointment));
  a1->title = "Meeting with Bob";
  a1->description = "Discuss project plans";
  a1->start_hour = 10;
  a1->start_minute = 0;
  a1->end_hour = 11;
  a1->end_minute = 0;

  appointment *a2 = malloc(sizeof(appointment));
  a2->title = "Lunch with Mary";
  a2->description = "Catch up on personal stuff";
  a2->start_hour = 12;
  a2->start_minute = 0;
  a2->end_hour = 13;
  a2->end_minute = 0;

  appointment *a3 = malloc(sizeof(appointment));
  a3->title = "Meeting with team";
  a3->description = "Review progress on project";
  a3->start_hour = 14;
  a3->start_minute = 0;
  a3->end_hour = 15;
  a3->end_minute = 0;

  list_insert(l, a1);
  list_insert(l, a2);
  list_insert(l, a3);

  list_print(l);

  return 0;
}