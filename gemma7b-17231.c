//Gemma-7B DATASET v1.0 Category: Database querying ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUERY_SIZE 1024

typedef struct Query {
  char *query_text;
  int query_length;
  struct Query *next;
} Query;

int main() {
  Query *head = NULL;
  char query_text[MAX_QUERY_SIZE];

  // Insert queries
  printf("Enter your query: ");
  fgets(query_text, MAX_QUERY_SIZE, stdin);
  InsertQuery(&head, query_text);

  printf("Enter your query: ");
  fgets(query_text, MAX_QUERY_SIZE, stdin);
  InsertQuery(&head, query_text);

  // Print queries
  PrintQueries(head);

  // Search for a query
  printf("Enter your search query: ");
  fgets(query_text, MAX_QUERY_SIZE, stdin);
  SearchForQuery(head, query_text);

  return 0;
}

void InsertQuery(Query **head, char *query_text) {
  Query *new_query = malloc(sizeof(Query));
  new_query->query_text = strdup(query_text);
  new_query->query_length = strlen(query_text);
  new_query->next = NULL;

  if (*head == NULL) {
    *head = new_query;
  } else {
    (*head)->next = new_query;
  }
}

void PrintQueries(Query *head) {
  while (head) {
    printf("Query: %s\n", head->query_text);
    head = head->next;
  }
}

void SearchForQuery(Query *head, char *query_text) {
  while (head) {
    if (strcmp(head->query_text, query_text) == 0) {
      printf("Query found: %s\n", head->query_text);
    }
    head = head->next;
  }
}