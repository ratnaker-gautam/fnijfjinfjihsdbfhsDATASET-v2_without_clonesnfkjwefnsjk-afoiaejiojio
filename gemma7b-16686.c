//Gemma-7B DATASET v1.0 Category: Building a JSON Parser ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

typedef struct JSON_Node {
    char type;
    union {
        int number;
        double decimal;
        char *string;
        struct JSON_Node *object;
        struct JSON_Node *array;
    } data;
    struct JSON_Node *next;
} JSON_Node;

void parseJSON(char *jsonStr) {
    JSON_Node *head = NULL;
    JSON_Node *tail = NULL;

    // Allocate memory for the first node
    head = malloc(sizeof(JSON_Node));
    tail = head;

    // Parse the JSON string
    char *ptr = jsonStr;
    while (*ptr) {
        // Check for object start
        if (*ptr == '{') {
            tail->type = 'O';
            tail->data.object = malloc(sizeof(JSON_Node));
            tail = tail->data.object;
        }

        // Check for array start
        else if (*ptr == '[') {
            tail->type = 'A';
            tail->data.array = malloc(sizeof(JSON_Node));
            tail = tail->data.array;
        }

        // Check for string
        else if (*ptr >= 'a' && *ptr <= 'z') {
            tail->type = 'S';
            tail->data.string = malloc(MAX_BUFFER_SIZE);
            strcpy(tail->data.string, ptr);
            tail = tail->next;
        }

        // Check for number
        else if (*ptr >= '0' && *ptr <= '9') {
            tail->type = 'N';
            tail->data.number = atoi(ptr);
            tail = tail->next;
        }

        // Move to the next character
        ptr++;
    }

    // Free the memory allocated for the nodes
    freeJSON(head);
}

void freeJSON(JSON_Node *head) {
    JSON_Node *current = head;
    JSON_Node *next = NULL;

    while (current) {
        next = current->next;
        free(current);
        current = next;
    }
}

int main() {
    char *jsonStr = "{ 'name': 'John Doe', 'age': 30, 'interests': [ 'music', 'reading', 'coding' ] }";

    parseJSON(jsonStr);

    return 0;
}