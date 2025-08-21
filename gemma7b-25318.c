//Gemma-7B DATASET v1.0 Category: Building a JSON Parser ; Style: realistic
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

JsonNode* parseJson(char* jsonStr) {
    // Allocate memory for the JSON parser
    JsonNode* head = malloc(sizeof(JsonNode));
    head->next = NULL;

    // Create a stack to store the JSON data
    JsonNode* stack = NULL;

    // Iterate over the JSON string
    for (int i = 0; jsonStr[i] != '\0'; i++) {
        // Check if the character is a quote or a curly brace
        if (jsonStr[i] == '"' || jsonStr[i] == '{') {
            // Push the character onto the stack
            JsonNode* newNode = malloc(sizeof(JsonNode));
            newNode->type = jsonStr[i];
            newNode->next = NULL;
            if (stack) {
                stack->next = newNode;
            } else {
                stack = newNode;
            }
        } else if (jsonStr[i] == '}' || jsonStr[i] == ']') {
            // Pop the character from the stack
            if (stack) {
                free(stack->next);
                stack = stack->next;
            }
        } else if (jsonStr[i] == ':') {
            // Create a new JSON node for the key-value pair
            JsonNode* newNode = malloc(sizeof(JsonNode));
            newNode->type = 's';
            newNode->data.string = strdup(jsonStr + i + 1);
            newNode->next = NULL;

            // Push the new node onto the stack
            if (stack) {
                stack->next = newNode;
            } else {
                stack = newNode;
            }
        } else if (jsonStr[i] == ',') {
            // Create a new JSON node for the comma
            JsonNode* newNode = malloc(sizeof(JsonNode));
            newNode->type = ',';
            newNode->next = NULL;

            // Push the new node onto the stack
            if (stack) {
                stack->next = newNode;
            } else {
                stack = newNode;
            }
        } else {
            // Convert the character to an integer or a double
            int number = jsonStr[i] - '0';
            double decimal = (double)number;

            // Create a new JSON node for the number
            JsonNode* newNode = malloc(sizeof(JsonNode));
            newNode->type = 'n';
            newNode->data.number = number;
            newNode->next = NULL;

            // Push the new node onto the stack
            if (stack) {
                stack->next = newNode;
            } else {
                stack = newNode;
            }
        }
    }

    // Return the head of the JSON parser
    return head;
}

int main() {
    char* jsonStr = "{ 'name': 'John Doe', 'age': 30, 'interests': [ 'music', 'reading', 'coding' ] }";

    JsonNode* head = parseJson(jsonStr);

    // Print the JSON data
    for (JsonNode* node = head; node; node = node->next) {
        switch (node->type) {
            case 'n':
                printf("Number: %d\n", node->data.number);
                break;
            case 'd':
                printf("Decimal: %f\n", node->data.decimal);
                break;
            case 's':
                printf("String: %s\n", node->data.string);
                break;
            case 'o':
                printf("Object:\n");
                break;
            case 'a':
                printf("Array:\n");
                break;
            case ',':
                printf(",\n");
                break;
        }
    }

    return 0;
}