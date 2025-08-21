//Gemma-7B DATASET v1.0 Category: Building a JSON Parser ; Style: grateful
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

JSON_Node *JSON_Parse(char *json_string) {
    JSON_Node *head = NULL;
    JSON_Node *current = NULL;
    int i = 0;
    char buffer[MAX_BUFFER_SIZE];

    // Allocate memory for the first node
    head = malloc(sizeof(JSON_Node));
    current = head;

    // Copy the JSON string into the buffer
    strcpy(buffer, json_string);

    // Loop over the JSON string
    for (i = 0; buffer[i] != '\0'; i++) {
        // Check if the current character is the beginning of a key-value pair
        if (buffer[i] == '"') {
            // Allocate memory for the key
            current->data.string = malloc(MAX_BUFFER_SIZE);

            // Copy the key from the buffer
            strcpy(current->data.string, &buffer[i + 1]);

            // Move to the next character
            i++;

            // Check if the current character is the colon
            if (buffer[i] == ':') {
                // Allocate memory for the value
                current->next = malloc(sizeof(JSON_Node));
                current = current->next;
            }
        }

        // Check if the current character is a comma
        if (buffer[i] == ',') {
            // Allocate memory for the next node
            current->next = malloc(sizeof(JSON_Node));
            current = current->next;
        }
    }

    // Return the head of the JSON node
    return head;
}

int main() {
    char json_string[] = "{ 'name': 'John Doe', 'age': 30, ' hobbies': [ 'reading', 'writing', 'music' ] }";
    JSON_Node *head = JSON_Parse(json_string);

    // Print the JSON data
    for (JSON_Node *node = head; node; node = node->next) {
        switch (node->type) {
            case 'o':
                printf("Object:");
                break;
            case 'a':
                printf("Array:");
                break;
            case 's':
                printf("String: %s", node->data.string);
                break;
            case 'n':
                printf("Number: %d", node->data.number);
                break;
            case 'd':
                printf("Decimal: %lf", node->data.decimal);
                break;
        }

        printf("\n");
    }

    return 0;
}