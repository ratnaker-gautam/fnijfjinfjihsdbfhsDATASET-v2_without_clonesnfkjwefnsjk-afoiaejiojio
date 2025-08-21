//GEMINI-pro DATASET v1.0 Category: Palindrome Checker ; Style: expert-level
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TRUE 1
#define FALSE 0

typedef struct palindrome_node {
  char character;
  struct palindrome_node *next;
} palindrome_node;

palindrome_node *new_palindrome_node(char character) {
  palindrome_node *node = malloc(sizeof(palindrome_node));
  node->character = character;
  node->next = NULL;
  return node;
}

void free_palindrome_node(palindrome_node *node) {
  free(node);
}

void push(palindrome_node **head, char character) {
  palindrome_node *new_node = new_palindrome_node(character);
  new_node->next = *head;
  *head = new_node;
}

char pop(palindrome_node **head) {
  if (*head == NULL) {
    return '\0';
  }
  char character = (*head)->character;
  palindrome_node *next_node = (*head)->next;
  free_palindrome_node(*head);
  *head = next_node;
  return character;
}

int is_palindrome(char *string) {
  size_t length = strlen(string);
  palindrome_node *stack = NULL;
  for (size_t i = 0; i < length; i++) {
    char character = tolower(string[i]);
    if (isalpha(character)) {
      push(&stack, character);
    }
  }
  for (size_t i = 0; i < length; i++) {
    char character = tolower(string[i]);
    if (isalpha(character) && pop(&stack) != character) {
      return FALSE;
    }
  }
  return TRUE;
}

int main() {
  char string1[] = "racecar";
  char string2[] = "level";
  char string3[] = "kayak";
  char string4[] = "step on no pets";
  char string5[] = "hello world";

  printf("%s: %s\n", string1, is_palindrome(string1) ? "Palindrome" : "Not a palindrome");
  printf("%s: %s\n", string2, is_palindrome(string2) ? "Palindrome" : "Not a palindrome");
  printf("%s: %s\n", string3, is_palindrome(string3) ? "Palindrome" : "Not a palindrome");
  printf("%s: %s\n", string4, is_palindrome(string4) ? "Palindrome" : "Not a palindrome");
  printf("%s: %s\n", string5, is_palindrome(string5) ? "Palindrome" : "Not a palindrome");

  return 0;
}