//Gemma-7B DATASET v1.0 Category: Database querying ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUERY_SIZE 1024

typedef struct Query {
  char **keywords;
  int num_keywords;
  char query_text;
  struct Query *next;
} Query;

Query *head = NULL;

void add_query(char **keywords, int num_keywords, char query_text) {
  Query *new_query = malloc(sizeof(Query));
  new_query->keywords = keywords;
  new_query->num_keywords = num_keywords;
  new_query->query_text = query_text;
  new_query->next = NULL;

  if (head == NULL) {
    head = new_query;
  } else {
    head->next = new_query;
  }
}

int main() {
  char **keywords1 = {"apple", "banana", "orange"};
  add_query(keywords1, 3, 'a');

  char **keywords2 = {"banana", "cherry", "mango"};
  add_query(keywords2, 3, 'b');

  char **keywords3 = {"orange", "mango", "grapefruit"};
  add_query(keywords3, 3, 'c');

  char query_text = 'a';

  search_queries(query_text);

  return 0;
}

void search_queries(char query_text) {
  Query *current_query = head;

  while (current_query) {
    char **keywords = current_query->keywords;
    int num_keywords = current_query->num_keywords;

    for (int i = 0; i < num_keywords; i++) {
      if (strcmp(keywords[i], query_text) == 0) {
        printf("Query text: %c\n", current_query->query_text);
      }
    }

    current_query = current_query->next;
  }
}