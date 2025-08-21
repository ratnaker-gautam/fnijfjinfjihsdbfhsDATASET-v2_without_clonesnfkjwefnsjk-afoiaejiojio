//Gemma-7B DATASET v1.0 Category: Building a JSON Parser ; Style: enthusiastic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_BUFFER_SIZE 1024

typedef struct JSON_Node {
    char type;
    union {
        int number;
        double decimal;
        char *string;
        struct JSON_Node *object;
        struct JSON_Node **array;
    } data;
    struct JSON_Node *next;
} JSON_Node;

JSON_Node *parse_json(char *json_string) {
    JSON_Node *head = NULL;
    JSON_Node *tail = NULL;
    int i = 0;
    char buffer[MAX_BUFFER_SIZE];

    // Allocate memory for the JSON node
    head = malloc(sizeof(JSON_Node));
    tail = head;

    // Copy the JSON string into the buffer
    strncpy(buffer, json_string, MAX_BUFFER_SIZE);

    // Iterate over the JSON string
    for (i = 0; buffer[i] != '\0'; i++) {
        // Check if the current character is the beginning of an object or array
        if (buffer[i] == '{') {
            tail->type = 'o';
            tail->data.object = parse_json(buffer + i + 1);
            tail->next = NULL;
            tail = tail->data.object;
        } else if (buffer[i] == '[') {
            tail->type = 'a';
            tail->data.array = parse_json(buffer + i + 1);
            tail->next = NULL;
            tail = tail->data.array;
        } else if (buffer[i] == '"') {
            tail->type = 's';
            tail->data.string = malloc(MAX_BUFFER_SIZE);
            strncpy(tail->data.string, buffer + i + 1, MAX_BUFFER_SIZE - 1);
            tail->next = NULL;
            tail = tail->data.string;
        } else if (buffer[i] == ':', buffer[i + 1] == ',') {
            tail->type = 'n';
            tail->data.number = atoi(buffer + i + 2);
            tail->next = NULL;
            tail = tail->data.number;
        } else if (buffer[i] == '}') {
            return head;
        } else if (buffer[i] == ']') {
            return head;
        }
    }

    return head;
}

int main() {
    char json_string[] = "{ 'name': 'John Doe', 'age': 30, 'interests': [ 'music', 'reading', 'coding' ] }";
    JSON_Node *head = parse_json(json_string);

    // Print the JSON data
    printf("Name: %s\n", head->data.object->data.string);
    printf("Age: %d\n", head->data.object->data.number);
    printf("Interests:\n");
    for (JSON_Node *node = head->data.object->data.array; node; node = node->next) {
        printf("- %s\n", node->data.string);
    }

    return 0;
}