//Gemma-7B DATASET v1.0 Category: Building a JSON Parser ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

typedef struct JsonNode {
    char type;
    union {
        struct JsonNode* array;
        struct JsonNode* object;
        char* string;
        int number;
    } data;
    struct JsonNode* next;
} JsonNode;

void parseJson(char* jsonStr) {
    JsonNode* head = NULL;
    JsonNode* tail = NULL;

    // Allocate memory for the first node
    head = malloc(sizeof(JsonNode));
    tail = head;

    // Parse the JSON string
    char* p = jsonStr;
    while (*p) {
        // Check for the start of an array or object
        if (*p == '[') {
            tail->type = 'a';
            tail->data.array = malloc(sizeof(JsonNode));
            tail = tail->data.array;
        } else if (*p == '{') {
            tail->type = 'o';
            tail->data.object = malloc(sizeof(JsonNode));
            tail = tail->data.object;
        } else if (*p == '"') {
            // Parse the string value
            char* str = malloc(MAX_BUFFER_SIZE);
            int i = 0;
            while (*p != '"') {
                str[i++] = *p;
                p++;
            }
            str[i] = '\0';
            tail->type = 's';
            tail->data.string = str;
            tail = tail->next;
        } else if (*p == ':') {
            // Parse the number value
            int number = atoi(p);
            tail->type = 'n';
            tail->data.number = number;
            tail = tail->next;
        } else if (*p == ',') {
            // Move to the next node
            tail->next = malloc(sizeof(JsonNode));
            tail = tail->next;
        } else if (*p == '}') {
            // End of an array or object
            tail = tail->next;
        }

        p++;
    }

    // Free the memory allocated for the JSON nodes
    freeJson(head);
}

void freeJson(JsonNode* head) {
    JsonNode* current = head;
    JsonNode* next = NULL;

    while (current) {
        next = current->next;
        free(current);
        current = next;
    }
}

int main() {
    char* jsonStr = "{ 'name': 'John Doe', 'age': 30, 'interests': ['music', 'reading', 'coding'] }";
    parseJson(jsonStr);

    return 0;
}