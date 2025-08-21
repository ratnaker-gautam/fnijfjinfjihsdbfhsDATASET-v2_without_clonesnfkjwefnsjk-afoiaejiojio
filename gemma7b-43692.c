//Gemma-7B DATASET v1.0 Category: Building a JSON Parser ; Style: introspective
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

JSON_Node *parse_json(char *json_string) {
    JSON_Node *head = NULL;
    JSON_Node *tail = NULL;

    // Allocate memory for the first node
    head = malloc(sizeof(JSON_Node));
    tail = head;

    // Tokenize the JSON string
    char *token = strtok(json_string, ",");

    // Iterate over the tokens
    while (token) {
        // Create a new node
        JSON_Node *new_node = malloc(sizeof(JSON_Node));

        // Set the node's type
        new_node->type = token[0];

        // Set the node's data
        switch (new_node->type) {
            case 'n':
                new_node->data.number = atoi(token);
                break;
            case 'd':
                new_node->data.decimal = atof(token);
                break;
            case 's':
                new_node->data.string = strdup(token);
                break;
            case 'o':
                new_node->data.object = parse_json(token);
                break;
            case 'a':
                new_node->data.array = parse_json(token);
                break;
        }

        // Add the new node to the tail
        tail->next = new_node;
        tail = new_node;
        
        // Get the next token
        token = strtok(NULL, ",");
    }

    // Return the head node
    return head;
}

int main() {
    char json_string[] = "{ 'name': 'John Doe', 'age': 30, 'interests': ['music', 'reading', 'coding'] }";
    JSON_Node *parsed_json = parse_json(json_string);

    // Print the parsed JSON data
    printf("Name: %s\n", parsed_json->data.object->data.string);
    printf("Age: %d\n", parsed_json->data.object->data.number);
    printf("Interests: ");
    for (JSON_Node *interest = parsed_json->data.object->data.array; interest; interest = interest->next) {
        printf("%s, ", interest->data.string);
    }
    printf("\n");

    return 0;
}