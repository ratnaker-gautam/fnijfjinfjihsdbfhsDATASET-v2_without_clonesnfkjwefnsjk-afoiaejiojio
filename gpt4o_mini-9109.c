//GPT-4o-mini DATASET v1.0 Category: Building a JSON Parser ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_BUFFER 1024

typedef struct JsonValue {
    char *key;
    char *value;
    struct JsonValue *next;
} JsonValue;

JsonValue* parse_json(const char* json);
void trim_whitespace(char* str);
void free_values(JsonValue *head);
void print_values(JsonValue *head);

int main() {
    const char *json_data = "{\"name\": \"Alice\", \"age\": \"30\", \"city\": \"Wonderland\"}";
    JsonValue *parsed_values = parse_json(json_data);
    
    print_values(parsed_values);
    
    free_values(parsed_values);
    return 0;
}

JsonValue* parse_json(const char* json) {
    JsonValue *head = NULL;
    JsonValue *current = NULL;
    char key[MAX_BUFFER], value[MAX_BUFFER];
    const char *p = json;
    
    while (*p) {
        // Skip leading whitespaces and braces
        while (isspace(*p) || *p == '{') p++;
        
        // Read key
        if (*p != '\"') break; // Expecting a quote
        p++;
        char *key_start = p;
        while (*p && *p != '\"') p++;
        strncpy(key, key_start, p - key_start);
        key[p - key_start] = '\0';
        trim_whitespace(key);
        
        // Skip colon
        p++;
        while (isspace(*p)) p++;
        
        // Read value
        if (*p != '\"') break; // Expecting a quote
        p++;
        char *value_start = p;
        while (*p && *p != '\"') p++;
        strncpy(value, value_start, p - value_start);
        value[p - value_start] = '\0';
        trim_whitespace(value);
        
        // Create a new JsonValue node
        JsonValue *new_value = (JsonValue*)malloc(sizeof(JsonValue));
        new_value->key = strdup(key);
        new_value->value = strdup(value);
        new_value->next = NULL;
        
        // Insert into linked list
        if (head == NULL) {
            head = new_value;
            current = head;
        } else {
            current->next = new_value;
            current = new_value;
        }
        
        // Skip trailing whitespace
        while (isspace(*p) || *p == ',') p++;
    }
    
    return head;
}

void trim_whitespace(char* str) {
    int start = 0, end = strlen(str) - 1;
    
    while (isspace(str[start])) start++;
    while (end >= start && isspace(str[end])) end--;
    
    if (start > end) {
        str[0] = '\0';
    } else {
        memmove(str, str + start, end - start + 1);
        str[end - start + 1] = '\0';
    }
}

void print_values(JsonValue *head) {
    JsonValue *current = head;
    printf("Parsed JSON Values:\n");
    while (current != NULL) {
        printf("Key: %s, Value: %s\n", current->key, current->value);
        current = current->next;
    }
}

void free_values(JsonValue *head) {
    JsonValue *current = head;
    while (current != NULL) {
        JsonValue *temp = current;
        current = current->next;
        free(temp->key);
        free(temp->value);
        free(temp);
    }
}