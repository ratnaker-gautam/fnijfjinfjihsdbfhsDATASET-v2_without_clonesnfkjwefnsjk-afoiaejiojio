//GPT-4o-mini DATASET v1.0 Category: Building a JSON Parser ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LENGTH 256
#define MAX_VALUE_LENGTH 256

typedef struct KeyValue {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
    struct KeyValue* next;
} KeyValue;

KeyValue* create_key_value(const char* key, const char* value) {
    KeyValue* kv = (KeyValue*)malloc(sizeof(KeyValue));
    if (kv) {
        strncpy(kv->key, key, MAX_KEY_LENGTH);
        strncpy(kv->value, value, MAX_VALUE_LENGTH);
        kv->next = NULL;
    }
    return kv;
}

void free_key_value_list(KeyValue* head) {
    KeyValue* temp;
    while (head) {
        temp = head;
        head = head->next;
        free(temp);
    }
}

void trim_whitespace(char** str) {
    char *end;

    // Trim leading space
    while (isspace((unsigned char)**str)) (*str)++;

    // Trim trailing space
    end = *str + strlen(*str) - 1;
    while (end > *str && isspace((unsigned char)*end)) end--;

    *(end + 1) = '\0';
}

int parse_string(char** json, char* buffer) {
    char* start = *json;
    (*json)++; // Skip the opening quote
    while (**json && **json != '"') {
        if (**json == '\\') (*json)++; // Skip escape character
        buffer[strlen(buffer)] = **json;
        (*json)++;
    }
    buffer[strlen(buffer)] = '\0'; // Null-terminate the string
    (*json)++; // Skip the closing quote
    return (*json > start); // Return success if we consumed the string
}

int parse_key_value(char** json, KeyValue** head) {
    char key[MAX_KEY_LENGTH] = {0};
    char value[MAX_VALUE_LENGTH] = {0};
    
    // Parse key
    if (!parse_string(json, key)) return 0;

    // Skip whitespace
    trim_whitespace(json);
    if (**json != ':') return 0;
    (*json)++; // Skip ':'
    
    // Skip whitespace
    trim_whitespace(json);
    
    // Parse value
    if (!parse_string(json, value)) return 0;

    // Create and add to list
    KeyValue* kv = create_key_value(key, value);
    kv->next = *head;
    *head = kv;

    return 1; // Return success
}

KeyValue* parse_json(const char* json_string) {
    KeyValue* head = NULL;
    char* json = (char*)json_string;
    
    trim_whitespace(&json);
    if (*json != '{') return NULL; // Must start with '{'
    json++; // Skip '{'

    while (*json) {
        trim_whitespace(&json);
        if (*json == '}') break; // End of JSON object
        if (!parse_key_value(&json, &head)) {
            free_key_value_list(head);
            return NULL; // Failed to parse
        }
        
        trim_whitespace(&json);
        if (*json == ',') json++; // Skip the comma
    }

    return head; // Return the list of key-values
}

void print_key_value_list(KeyValue* head) {
    while (head) {
        printf("Key: %s, Value: %s\n", head->key, head->value);
        head = head->next;
    }
}

int main() {
    const char* json_string = "{\"name\": \"John\", \"age\": \"25\", \"city\": \"New York\"}";
    
    KeyValue* parsed_data = parse_json(json_string);
    
    if (parsed_data) {
        print_key_value_list(parsed_data);
        free_key_value_list(parsed_data);
    } else {
        printf("Failed to parse JSON data.\n");
    }

    return 0;
}