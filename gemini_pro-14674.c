//GEMINI-pro DATASET v1.0 Category: Educational ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct node {
  int data;
  struct node *next;
} node_t;

typedef struct list {
  node_t *head;
  node_t *tail;
  int size;
} list_t;

list_t *create_list() {
  list_t *list = (list_t *)malloc(sizeof(list_t));
  list->head = NULL;
  list->tail = NULL;
  list->size = 0;
  return list;
}

void insert_at_head(list_t *list, int data) {
  node_t *new_node = (node_t *)malloc(sizeof(node_t));
  new_node->data = data;
  new_node->next = list->head;
  list->head = new_node;
  if (list->tail == NULL) {
    list->tail = new_node;
  }
  list->size++;
}

void insert_at_tail(list_t *list, int data) {
  node_t *new_node = (node_t *)malloc(sizeof(node_t));
  new_node->data = data;
  new_node->next = NULL;
  if (list->tail == NULL) {
    list->head = new_node;
    list->tail = new_node;
  } else {
    list->tail->next = new_node;
    list->tail = new_node;
  }
  list->size++;
}

void insert_at_index(list_t *list, int index, int data) {
  node_t *new_node = (node_t *)malloc(sizeof(node_t));
  new_node->data = data;
  if (index == 0) {
    insert_at_head(list, data);
  } else if (index == list->size) {
    insert_at_tail(list, data);
  } else {
    node_t *current = list->head;
    for (int i = 0; i < index - 1; i++) {
      current = current->next;
    }
    new_node->next = current->next;
    current->next = new_node;
    list->size++;
  }
}

void delete_at_head(list_t *list) {
  if (list->head == NULL) {
    return;
  }
  node_t *temp = list->head;
  list->head = list->head->next;
  if (list->head == NULL) {
    list->tail = NULL;
  }
  free(temp);
  list->size--;
}

void delete_at_tail(list_t *list) {
  if (list->tail == NULL) {
    return;
  }
  node_t *current = list->head;
  if (current->next == NULL) {
    list->head = NULL;
    list->tail = NULL;
    free(current);
  } else {
    while (current->next != list->tail) {
      current = current->next;
    }
    list->tail = current;
    current->next = NULL;
    free(current->next);
  }
  list->size--;
}

void delete_at_index(list_t *list, int index) {
  if (index == 0) {
    delete_at_head(list);
  } else if (index == list->size - 1) {
    delete_at_tail(list);
  } else {
    node_t *current = list->head;
    for (int i = 0; i < index - 1; i++) {
      current = current->next;
    }
    node_t *temp = current->next;
    current->next = temp->next;
    free(temp);
    list->size--;
  }
}

void print_list(list_t *list) {
  node_t *current = list->head;
  while (current != NULL) {
    printf("%d ", current->data);
    current = current->next;
  }
  printf("\n");
}

int main() {
  list_t *list = create_list();
  insert_at_tail(list, 1);
  insert_at_tail(list, 2);
  insert_at_tail(list, 3);
  insert_at_tail(list, 4);
  insert_at_tail(list, 5);
  print_list(list);
  delete_at_head(list);
  delete_at_tail(list);
  delete_at_index(list, 2);
  print_list(list);
  return 0;
}