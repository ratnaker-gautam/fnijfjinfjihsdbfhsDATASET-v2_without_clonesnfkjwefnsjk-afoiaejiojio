//GPT-4o-mini DATASET v1.0 Category: Building a JSON Parser ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_JSON_SIZE 1024
#define MAX_KEY_SIZE 256
#define MAX_VALUE_SIZE 256

typedef enum { JSON_OBJECT, JSON_STRING, JSON_NUMBER, JSON_END } JsonType;

typedef struct JsonNode {
    char key[MAX_KEY_SIZE];
    char value[MAX_VALUE_SIZE];
    struct JsonNode *next;
    JsonType type;
} JsonNode;

JsonNode* create_node(const char* key, const char* value, JsonType type) {
    JsonNode* node = (JsonNode*)malloc(sizeof(JsonNode));
    if (node == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    strncpy(node->key, key, MAX_KEY_SIZE);
    strncpy(node->value, value, MAX_VALUE_SIZE);
    node->type = type;
    node->next = NULL;
    return node;
}

void add_node(JsonNode** head, const char* key, const char* value, JsonType type) {
    JsonNode* new_node = create_node(key, value, type);
    new_node->next = *head;
    *head = new_node;
}

void free_nodes(JsonNode* head) {
    JsonNode* current = head;
    while (current != NULL) {
        JsonNode* next = current->next;
        free(current);
        current = next;
    }
}

void trim_whitespace(const char** str) {
    while (isspace(**str)) (*str)++;
}

void parse_string(const char** str, char* output) {
    if (**str != '\"') return;
    (*str)++;
    const char* start = *str;
    while (**str != '\"' && **str != '\0') {
        if (**str == '\\') (*str)++; // Skip escaped character
        (*str)++;
    }
    strncpy(output, start, *str - start);
    output[*str - start] = '\0';
    (*str)++;
}

void parse_value(const char** str, char* key, char* value) {
    trim_whitespace(str);
    if (**str == '\"') {
        parse_string(str, value);
        add_node(NULL, key, value, JSON_STRING);
    } else if (isdigit(**str) || **str == '-') {
        const char* start = *str;
        while (isdigit(**str) || **str == '-' || **str == '.') (*str)++;
        strncpy(value, start, *str - start);
        value[*str - start] = '\0';
        add_node(NULL, key, value, JSON_NUMBER);
    }
}

void parse_object(const char** str, JsonNode** head) {
    while (**str != '}' && **str != '\0') {
        char key[MAX_KEY_SIZE] = {0};
        char value[MAX_VALUE_SIZE] = {0};

        // Parse key
        parse_string(str, key);
        trim_whitespace(str);
        if (**str == ':') (*str)++;
        parse_value(str, key, value);
        
        add_node(head, key, value, JSON_END);
        trim_whitespace(str);
        if (**str == ',') (*str)++;
    }
}

JsonNode* parse_json(const char* json) {
    const char* p = json;
    JsonNode* head = NULL;

    trim_whitespace(&p);
    if (*p == '{') {
        p++;
        parse_object(&p, &head);
    }
    
    return head;
}

void print_json(JsonNode* head) {
    JsonNode* current = head;
    while (current != NULL) {
        printf("Key: %s, Value: %s, Type: %s\n", 
               current->key, 
               current->value, 
               (current->type == JSON_STRING) ? "String" : "Number");
        current = current->next;
    }
}

int main() {
    const char* json = "{\"name\":\"John\", \"age\":30, \"isStudent\":false, \"city\":\"New York\"}";
    
    JsonNode* parsed_json = parse_json(json);
    print_json(parsed_json);
    free_nodes(parsed_json);
    
    return 0;
}