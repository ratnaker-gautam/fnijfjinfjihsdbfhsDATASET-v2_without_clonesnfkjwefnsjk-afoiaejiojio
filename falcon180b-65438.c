//Falcon-180B DATASET v1.0 Category: Building a JSON Parser ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Define a structure to hold the JSON data
typedef struct {
    char *key;
    char *value;
} json_data;

// Create a linked list to hold the JSON data
typedef struct node {
    json_data data;
    struct node *next;
} node;

// Function to create a new node
node* create_node(json_data data) {
    node* new_node = (node*)malloc(sizeof(node));
    new_node->data = data;
    new_node->next = NULL;
    return new_node;
}

// Function to add a new node to the end of the list
void add_node(node** head, json_data data) {
    node* new_node = create_node(data);
    if (*head == NULL) {
        *head = new_node;
    } else {
        node* temp = *head;
        while (temp->next!= NULL) {
            temp = temp->next;
        }
        temp->next = new_node;
    }
}

// Function to print the JSON data in a readable format
void print_json(node* head) {
    node* temp = head;
    while (temp!= NULL) {
        printf("Key: %s, Value: %s\n", temp->data.key, temp->data.value);
        temp = temp->next;
    }
}

// Function to parse the JSON string and create a linked list
node* parse_json(char* json_string) {
    char* token = strtok(json_string, "{}[],:");
    node* head = NULL;
    while (token!= NULL) {
        if (strlen(token) > 0) {
            if (token[0] == '{' || token[0] == '[') {
                json_data data;
                data.key = strdup(token);
                data.value = NULL;
                add_node(&head, data);
            } else if (token[0] == '}' || token[0] == ']') {
                json_data data;
                data.key = NULL;
                data.value = strdup(token);
                add_node(&head, data);
            } else if (token[0] == ',') {
                continue;
            } else {
                json_data data;
                data.key = strdup(token);
                data.value = strdup("");
                add_node(&head, data);
            }
        }
        token = strtok(NULL, "{}[],:");
    }
    return head;
}

// Main function to test the JSON parser
int main() {
    char* json_string = "{\"name\":\"John\",\"age\":30,\"city\":\"New York\"}";
    node* head = parse_json(json_string);
    print_json(head);
    return 0;
}