//Gemma-7B DATASET v1.0 Category: Building a JSON Parser ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

typedef struct JSON_Node {
    char type;
    union {
        int number;
        double decimal;
        char* string;
        struct JSON_Node* object;
        struct JSON_Node* array;
    } data;
    struct JSON_Node* next;
} JSON_Node;

JSON_Node* parseJSON(char* jsonStr) {
    JSON_Node* head = NULL;
    JSON_Node* tail = NULL;

    // Allocate memory for the first node
    head = malloc(sizeof(JSON_Node));
    tail = head;

    // Parse the JSON string
    char* current = jsonStr;
    char* end = jsonStr + strlen(jsonStr);

    // Loop over the JSON elements
    while (current < end) {
        // Check for object start
        if (*current == '{') {
            // Create a new node for the object
            JSON_Node* newNode = malloc(sizeof(JSON_Node));
            newNode->type = 'o';
            newNode->data.object = NULL;
            newNode->next = NULL;

            // Add the new node to the end of the list
            tail->next = newNode;
            tail = newNode;
        }

        // Check for array start
        else if (*current == '[') {
            // Create a new node for the array
            JSON_Node* newNode = malloc(sizeof(JSON_Node));
            newNode->type = 'a';
            newNode->data.array = NULL;
            newNode->next = NULL;

            // Add the new node to the end of the list
            tail->next = newNode;
            tail = newNode;
        }

        // Check for string
        else if (*current >= 'a' && *current <= 'z') {
            // Create a new node for the string
            JSON_Node* newNode = malloc(sizeof(JSON_Node));
            newNode->type = 's';
            newNode->data.string = strdup(current);
            newNode->next = NULL;

            // Add the new node to the end of the list
            tail->next = newNode;
            tail = newNode;
        }

        // Check for number
        else if (*current >= '0' && *current <= '9') {
            // Create a new node for the number
            JSON_Node* newNode = malloc(sizeof(JSON_Node));
            newNode->type = 'n';
            newNode->data.number = atoi(current);
            newNode->next = NULL;

            // Add the new node to the end of the list
            tail->next = newNode;
            tail = newNode;
        }

        // Move to the next character
        current++;
    }

    // Return the head of the JSON node list
    return head;
}

int main() {
    char* jsonStr = "{ 'name': 'John Doe', 'age': 30, ' hobbies': ['music', 'reading'] }";

    JSON_Node* head = parseJSON(jsonStr);

    // Print the JSON data
    JSON_Node* current = head;
    while (current) {
        switch (current->type) {
            case 'o':
                printf("Object:\n");
                break;
            case 'a':
                printf("Array:\n");
                break;
            case 's':
                printf("String: %s\n", current->data.string);
                break;
            case 'n':
                printf("Number: %d\n", current->data.number);
                break;
        }

        current = current->next;
    }

    return 0;
}