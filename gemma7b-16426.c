//Gemma-7B DATASET v1.0 Category: Building a JSON Parser ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

typedef struct Node {
  char *data;
  struct Node *next;
} Node;

void parseJSON(char *jsonStr) {
  Node *head = NULL;
  char *buffer = malloc(MAX_BUFFER_SIZE);
  int i = 0;
  int state = 0;

  for (; i < strlen(jsonStr); i++) {
    switch (state) {
      case 0:
        if (jsonStr[i] == '{') {
          head = malloc(sizeof(Node));
          head->data = malloc(MAX_BUFFER_SIZE);
          head->next = NULL;
          state = 1;
        }
        break;
      case 1:
        if (jsonStr[i] == '}') {
          state = 0;
          free(head->data);
          free(head);
        } else if (jsonStr[i] == '"') {
          state = 2;
        } else {
          strcpy(head->data, &jsonStr[i]);
        }
        break;
      case 2:
        if (jsonStr[i] == '"') {
          state = 1;
          printf("%s\n", head->data);
        } else {
          strcat(head->data, &jsonStr[i]);
        }
        break;
    }
  }

  free(buffer);
}

int main() {
  char *jsonStr = "{ 'name': 'John Doe', 'age': 30, 'interests': ['music', 'reading', 'coding'] }";
  parseJSON(jsonStr);

  return 0;
}