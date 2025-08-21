//Gemma-7B DATASET v1.0 Category: Building a JSON Parser ; Style: Cyberpunk
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_BUFFER_SIZE 1024

typedef struct JsonNode {
  char type;
  union {
    char *str;
    int num;
  } data;
  struct JsonNode *next;
} JsonNode;

JsonNode *parseJson(char *jsonStr) {
  JsonNode *head = NULL;
  JsonNode *currNode = NULL;
  int i = 0;
  char buffer[MAX_BUFFER_SIZE];

  while (jsonStr[i] && i < MAX_BUFFER_SIZE) {
    switch (jsonStr[i]) {
      case '"':
        if (currNode) {
          currNode->type = 's';
          currNode->data.str = malloc(MAX_BUFFER_SIZE);
          strcpy(currNode->data.str, &jsonStr[i + 1]);
        } else {
          head = malloc(sizeof(JsonNode));
          currNode = head;
          currNode->type = 's';
          currNode->data.str = malloc(MAX_BUFFER_SIZE);
          strcpy(currNode->data.str, &jsonStr[i + 1]);
        }
        i++;
        break;
      case ' ':
      case ',':
      case ':':
      case '}':
      case ']':
        if (currNode) {
          currNode->next = malloc(sizeof(JsonNode));
          currNode = currNode->next;
          currNode->type = 'n';
          currNode->data.num = atoi(&jsonStr[i]);
        } else {
          head = malloc(sizeof(JsonNode));
          currNode = head;
          currNode->type = 'n';
          currNode->data.num = atoi(&jsonStr[i]);
        }
        i++;
        break;
    }
  }

  return head;
}

int main() {
  char jsonStr[] = "{ \"name\": \"John Doe\", \"age\": 30 }";
  JsonNode *head = parseJson(jsonStr);

  while (head) {
    switch (head->type) {
      case 's':
        printf("String: %s\n", head->data.str);
        break;
      case 'n':
        printf("Number: %d\n", head->data.num);
        break;
    }
    head = head->next;
  }

  return 0;
}