//Gemma-7B DATASET v1.0 Category: Building a JSON Parser ; Style: high level of detail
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
        struct JSON_Node* array;
        struct JSON_Node* object;
    } data;
    struct JSON_Node* next;
} JSON_Node;

JSON_Node* parse_json(char* json_string) {
    JSON_Node* head = NULL;
    JSON_Node* tail = NULL;

    // Allocate memory for the first node
    head = malloc(sizeof(JSON_Node));
    tail = head;

    // Parse the JSON string
    parse_json_string(head, json_string);

    // Return the head node
    return head;
}

void parse_json_string(JSON_Node* node, char* json_string) {
    char* p = json_string;
    char* end = json_string + strlen(json_string);

    // Iterate over the JSON string
    while (p < end) {
        // Check for quotes
        if (*p == '"') {
            parse_json_string_string(node, p);
        }
        // Check for brackets
        else if (*p == '{' || *p == '[') {
            parse_json_string_object_array(node, p);
        }
        // Check for numbers
        else if (*p >= '0' && *p <= '9') {
            parse_json_string_number(node, p);
        }
        // Increment the pointer
        p++;
    }
}

void parse_json_string_string(JSON_Node* node, char* str) {
    node->type = 's';
    node->data.string = malloc(strlen(str) + 1);
    strcpy(node->data.string, str);
}

void parse_json_string_object_array(JSON_Node* node, char* str) {
    node->type = 'a';
    node->data.array = malloc(sizeof(JSON_Node));
    node->data.array->next = NULL;
    parse_json_string(node->data.array, str);
}

void parse_json_string_number(JSON_Node* node, char* num) {
    node->type = 'n';
    node->data.number = atoi(num);
}

int main() {
    char* json_string = "{ 'name': 'John Doe', 'age': 30 }";
    JSON_Node* head = parse_json(json_string);

    // Print the JSON data
    printf("Name: %s\n", head->data.object->data.string);
    printf("Age: %d\n", head->data.object->data.number);

    return 0;
}