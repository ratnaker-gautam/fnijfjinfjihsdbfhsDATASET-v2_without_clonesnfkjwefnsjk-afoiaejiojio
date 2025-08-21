//GPT-4o-mini DATASET v1.0 Category: Building a JSON Parser ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_JSON_SIZE 1024

typedef struct JSONValue {
    char *key;
    char *value;
    struct JSONValue *next;
} JSONValue;

char *trim_whitespace(char *str) {
    while(isspace((unsigned char)*str)) str++;
    if(*str == 0) return str;
    char *end = str + strlen(str) - 1;
    while(end > str && isspace((unsigned char)*end)) end--;
    *(end + 1) = 0;
    return str;
}

JSONValue *create_json_value(const char *key, const char *value) {
    JSONValue *new_value = (JSONValue *)malloc(sizeof(JSONValue));
    new_value->key = strdup(key);
    new_value->value = strdup(value);
    new_value->next = NULL;
    return new_value;
}

void free_json_values(JSONValue *head) {
    JSONValue *current = head;
    JSONValue *next;
    while (current) {
        next = current->next;
        free(current->key);
        free(current->value);
        free(current);
        current = next;
    }
}

JSONValue *parse_json(const char *json_str) {
    JSONValue *head = NULL, **tail = &head;
    char key[128], value[128];
    const char *p = json_str;
    
    while (*p) {
        p = strchr(p, '"'); // Find the next quote
        if (!p) break;
        p++;
        char *k_start = p;
        p = strchr(p, '"'); // Find the ending quote
        if (!p) break;
        strncpy(key, k_start, p - k_start);
        key[p - k_start] = '\0';
        p += 2; // Skip the `:`
        
        p = trim_whitespace((char *)p);
        k_start = p;
        
        if (*p == '"') { // Value is a string
            p++;
            k_start = p;
            p = strchr(p, '"'); // Find the ending quote
            if (!p) break;
            strncpy(value, k_start, p - k_start);
            value[p - k_start] = '\0';
            p++; // Move past the closing quote
        } else {
            k_start = p;
            while (isdigit((unsigned char)*p) || *p == '-') p++;
            strncpy(value, k_start, p - k_start);
            value[p - k_start] = '\0';
        }
        
        JSONValue *new_value = create_json_value(trim_whitespace(key), trim_whitespace(value));
        *tail = new_value;
        tail = &new_value->next;
    }
    
    return head;
}

void print_json(JSONValue *head) {
    JSONValue *current = head;
    while (current) {
        printf("%s: %s\n", current->key, current->value);
        current = current->next;
    }
}

int main() {
    const char *json_data = "{\"name\": \"John\", \"age\": 30, \"city\": \"New York\"}";
    
    JSONValue *parsed_json = parse_json(json_data);
    print_json(parsed_json);
    
    free_json_values(parsed_json);
    return 0;
}