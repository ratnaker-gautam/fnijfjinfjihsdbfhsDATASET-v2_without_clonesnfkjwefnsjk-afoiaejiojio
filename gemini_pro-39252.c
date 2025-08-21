//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: dynamic
#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Define a node in a linked list
struct node {
  char *word;
  int count;
  struct node *next;
};

// Create a new node
struct node *new_node(char *word) {
  struct node *n = malloc(sizeof(struct node));
  n->word = strdup(word);
  n->count = 1;
  n->next = NULL;
  return n;
}

// Insert a node into a linked list
void insert_node(struct node **head, struct node *n) {
  if (*head == NULL) {
    *head = n;
  } else {
    n->next = *head;
    *head = n;
  }
}

// Search for a node in a linked list
struct node *find_node(struct node *head, char *word) {
  while (head != NULL) {
    if (strcmp(head->word, word) == 0) {
      return head;
    }
    head = head->next;
  }
  return NULL;
}

// Count the frequency of words in a string
struct node *count_words(char *str) {
  struct node *head = NULL;
  char *word;
  char *p = str;
  while ((word = strtok(p, " ,.")) != NULL) {
    p = NULL;
    word = strdup(word);
    for (int i = 0; word[i] != '\0'; i++) {
      word[i] = tolower(word[i]);
    }
    struct node *n = find_node(head, word);
    if (n == NULL) {
      n = new_node(word);
      insert_node(&head, n);
    } else {
      n->count++;
    }
  }
  return head;
}

// Print the frequency of words in a linked list
void print_words(struct node *head) {
  while (head != NULL) {
    printf("%s: %d\n", head->word, head->count);
    head = head->next;
  }
}

// Free the memory allocated for a linked list
void free_list(struct node *head) {
  while (head != NULL) {
    struct node *next = head->next;
    free(head->word);
    free(head);
    head = next;
  }
}

int main() {
  char str[] = "Hello world, hello world, hello C, C is fun.";

  struct node *head = count_words(str);
  print_words(head);

  free_list(head);

  return 0;
}