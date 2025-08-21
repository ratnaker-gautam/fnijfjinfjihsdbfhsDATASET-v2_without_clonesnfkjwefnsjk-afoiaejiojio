//GPT-4o-mini DATASET v1.0 Category: Building a JSON Parser ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *key;
    char *value;
} KeyValue;

typedef struct Node {
    KeyValue *kv;
    struct Node *next;
} Node;

Node *head = NULL;

// Function declarations
void insert(char *key, char *value);
void display(Node *node);
char *trim_whitespace(char *str);
int is_whitespace(char c);
void free_list(Node *node);

int main(void) {

    char json_input[256], key[128], value[128];
    printf("Enter your JSON-like text, oh gentle soul:\n");
    printf("Example: {\"name\":\"Romeo\", \"love\":\"Juliet\"}\n");
    fgets(json_input, 256, stdin);

    // Trim surrounding braces
    char *start = strchr(json_input, '{');
    char *end = strchr(json_input, '}');
    if (start && end) {
        *end = '\0'; // Cut off the closing brace
        start++; // Move past the opening brace
    } else {
        fprintf(stderr, "Alas! No proper JSON format found!\n");
        return 1;
    }

    char *token = strtok(start, ",");
    while (token) {
        // Separate key and value
        sscanf(token, "\"%[^\"]\":\"%[^\"]\"", key, value);
        
        // Remove whitespace
        char *trimmed_key = trim_whitespace(key);
        char *trimmed_value = trim_whitespace(value);

        // Insert into linked list
        insert(trimmed_key, trimmed_value);
        
        token = strtok(NULL, ",");
    }

    // Display the list of parsed key-value pairs
    printf("\nKey-Value Pairs:\n");
    display(head);
    
    // Clean up
    free_list(head);
    return 0;
}

void insert(char *key, char *value) {
    Node *new_node = malloc(sizeof(Node));
    new_node->kv = malloc(sizeof(KeyValue));
    new_node->kv->key = strdup(key);
    new_node->kv->value = strdup(value);
    new_node->next = head;
    head = new_node;
}

void display(Node *node) {
    while (node != NULL) {
        printf("%s: %s\n", node->kv->key, node->kv->value);
        node = node->next;
    }
}

char *trim_whitespace(char *str) {
    char *end;

    // Trim leading space
    while (is_whitespace(*str)) str++;

    // Trim trailing space
    end = str + strlen(str) - 1;
    while (end > str && is_whitespace(*end)) end--;

    // Null terminate after the last character
    *(end + 1) = '\0';

    return str;
}

int is_whitespace(char c) {
    return (c == ' ' || c == '\t' || c == '\n' || c == '\r');
}

void free_list(Node *node) {
    Node *temp;
    while (node != NULL) {
        temp = node;
        node = node->next;
        free(temp->kv->key);
        free(temp->kv->value);
        free(temp->kv);
        free(temp);
    }
}