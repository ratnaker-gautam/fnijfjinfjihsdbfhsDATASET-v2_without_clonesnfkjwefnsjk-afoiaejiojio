//GPT-4o-mini DATASET v1.0 Category: Building a JSON Parser ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_JSON_SIZE 1024
#define MAX_KEY_SIZE 256
#define MAX_VALUE_SIZE 256

typedef struct {
    char key[MAX_KEY_SIZE];
    char value[MAX_VALUE_SIZE];
} KeyValuePair;

typedef struct {
    KeyValuePair pairs[MAX_JSON_SIZE];
    int size;
} JSONObject;

// Function to trim whitespace
char *trim_whitespace(char *str) {
    char *end;
    
    while (isspace((unsigned char)*str)) str++;
    
    end = str + strlen(str) - 1;
    while (end > str && isspace((unsigned char)*end)) end--;

    *(end + 1) = '\0';
    
    return str;
}

// Function to parse a key-value pair
int parse_key_value(char *json, JSONObject *object) {
    char *key_start = strchr(json, '\"');
    if (!key_start) {
        return 0;
    }
    key_start++;
    
    char *key_end = strchr(key_start, '\"');
    if (!key_end) {
        return 0;
    }

    strncpy(object->pairs[object->size].key, key_start, key_end - key_start);
    object->pairs[object->size].key[key_end - key_start] = '\0';
    
    char *value_start = strtok(key_end + 1, ":");
    if (!value_start) {
        return 0;
    }
    value_start = trim_whitespace(value_start);
    
    // Handle string values
    if (*value_start == '\"') {
        value_start++;
        char *value_end = strchr(value_start, '\"');
        if (!value_end) {
            return 0;
        }
        
        strncpy(object->pairs[object->size].value, value_start, value_end - value_start);
        object->pairs[object->size].value[value_end - value_start] = '\0';
    } else {
        // Handle number or boolean
        char *end;
        if (strcmp(value_start, "true") == 0 || strcmp(value_start, "false") == 0) {
            strcpy(object->pairs[object->size].value, value_start);
        } else {
            long int value = strtol(value_start, &end, 10);
            if (end != value_start) {
                sprintf(object->pairs[object->size].value, "%ld", value);
            } else {
                return 0;
            }
        }
    }

    object->size++;
    return 1;
}

// Main JSON parsing function
void parse_json(char *json, JSONObject *object) {
    char *ptr = json;
    object->size = 0;

    while (*ptr) {
        if (!parse_key_value(ptr, object)) {
            printf("Error parsing JSON\n");
            return;
        }
        ptr += strlen(object->pairs[object->size - 1].key) + strlen(object->pairs[object->size - 1].value) + 3; // Adjust for key, value, and delimiter
        ptr = trim_whitespace(ptr);
    }
}

// Function to print the JSON object
void print_json_object(JSONObject *object) {
    for (int i = 0; i < object->size; i++) {
        printf("Key: %s, Value: %s\n", object->pairs[i].key, object->pairs[i].value);
    }
}

// Main function to demonstrate parsing
int main() {
    char json[MAX_JSON_SIZE] = "{\"name\": \"John\", \"age\": 30, \"is_student\": false, \"city\": \"New York\"}";
    JSONObject object;

    parse_json(json, &object);
    print_json_object(&object);

    return 0;
}