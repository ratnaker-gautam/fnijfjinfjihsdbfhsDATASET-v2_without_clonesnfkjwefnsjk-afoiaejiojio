//Gemma-7B DATASET v1.0 Category: Building a JSON Parser ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

typedef struct JsonNode {
    char type;
    union {
        int number;
        double decimal;
        char* string;
        struct JsonNode* object;
        struct JsonNode* array;
    } data;
    struct JsonNode* next;
} JsonNode;

void parseJson(char* jsonStr) {
    JsonNode* head = NULL;
    JsonNode* newNode = NULL;
    int i = 0;
    int length = strlen(jsonStr);

    for (i = 0; i < length; i++) {
        switch (jsonStr[i]) {
            case '"':
                newNode = malloc(sizeof(JsonNode));
                newNode->type = 's';
                newNode->data.string = strdup(&jsonStr[i + 1]);
                if (head == NULL) {
                    head = newNode;
                } else {
                    newNode->next = head;
                    head = newNode;
                }
                break;
            case '{' :
                newNode = malloc(sizeof(JsonNode));
                newNode->type = 'o';
                newNode->data.object = NULL;
                if (head == NULL) {
                    head = newNode;
                } else {
                    newNode->next = head;
                    head = newNode;
                }
                break;
            case '[':
                newNode = malloc(sizeof(JsonNode));
                newNode->type = 'a';
                newNode->data.array = NULL;
                if (head == NULL) {
                    head = newNode;
                } else {
                    newNode->next = head;
                    head = newNode;
                }
                break;
            case ',':
            case ':':
            case '}':
            case ']':
                break;
            default:
                newNode = malloc(sizeof(JsonNode));
                newNode->type = 'n';
                newNode->data.number = jsonStr[i] - '0';
                if (head == NULL) {
                    head = newNode;
                } else {
                    newNode->next = head;
                    head = newNode;
                }
                break;
        }
    }

    // Print the JSON data
    JsonNode* current = head;
    while (current) {
        switch (current->type) {
            case 's':
                printf("String: %s\n", current->data.string);
                break;
            case 'o':
                printf("Object: ");
                current = current->data.object;
                break;
            case 'a':
                printf("Array: ");
                current = current->data.array;
                break;
            case 'n':
                printf("Number: %d\n", current->data.number);
                break;
        }
        current = current->next;
    }
}

int main() {
    char jsonStr[] = "{ 'name': 'John Doe', 'age': 30, 'interests': ['music', 'reading', 'coding'] }";
    parseJson(jsonStr);

    return 0;
}