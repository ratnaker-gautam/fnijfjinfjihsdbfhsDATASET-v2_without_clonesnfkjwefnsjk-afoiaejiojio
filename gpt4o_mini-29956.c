//GPT-4o-mini DATASET v1.0 Category: Building a JSON Parser ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_BUFFER 1024
#define MAX_KEY_LEN 256

typedef enum {
    JSON_NULL,
    JSON_TRUE,
    JSON_FALSE,
    JSON_NUMBER,
    JSON_STRING,
    JSON_OBJECT,
    JSON_ARRAY
} JsonType;

typedef struct JsonValue {
    JsonType type;
    union {
        int boolean;      // For true/false
        double number;    // For numeric values
        char *string;     // For strings
        struct HashMap *object; // For JSON Object
        struct JsonValue **array; // For JSON Array
    } value;
    struct JsonValue *next; // For linked list of documents or arrays
} JsonValue;

typedef struct HashMap {
    char key[MAX_KEY_LEN];
    JsonValue *value;
    struct HashMap *next;
} HashMap;

// Function prototypes
JsonValue *parse_json(const char *json_string);
void free_json(JsonValue *json);
void print_json(const JsonValue *json, int indent);
void skip_whitespace(const char **json);
JsonValue *parse_value(const char **json);
JsonValue *parse_object(const char **json);
JsonValue *parse_array(const char **json);
JsonValue *parse_string(const char **json);
JsonValue *parse_number(const char **json);
JsonValue *parse_true(const char **json);
JsonValue *parse_false(const char **json);
JsonValue *parse_null(const char **json);

// Main function
int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <json_string>\n", argv[0]);
        return EXIT_FAILURE;
    }

    JsonValue *json = parse_json(argv[1]);
    if (json) {
        print_json(json, 0);
        free_json(json);
    } else {
        fprintf(stderr, "Failed to parse JSON\n");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}

// Function to parse JSON
JsonValue *parse_json(const char *json_string) {
    const char *json = json_string;
    skip_whitespace(&json);
    return parse_value(&json);
}

// Function to parse a JSON value
JsonValue *parse_value(const char **json) {
    if (**json == '{') return parse_object(json);
    if (**json == '[') return parse_array(json);
    if (**json == '"') return parse_string(json);
    if (isdigit(**json) || **json == '-') return parse_number(json);
    if (strncmp(*json, "true", 4) == 0) return parse_true(json);
    if (strncmp(*json, "false", 5) == 0) return parse_false(json);
    if (strncmp(*json, "null", 4) == 0) return parse_null(json);
    return NULL;
}

// Function to parse a JSON object
JsonValue *parse_object(const char **json) {
    HashMap *head = NULL, **current = &head;
    (*json)++; // Skip '{'
    skip_whitespace(json);

    while (**json != '}') {
        if (**json != '"') return NULL;
        JsonValue *key = parse_string(json);
        
        skip_whitespace(json);
        if (**json != ':') return NULL;
        (*json)++; // Skip ':'
        
        skip_whitespace(json);
        JsonValue *value = parse_value(json);
        
        HashMap *entry = malloc(sizeof(HashMap));
        strncpy(entry->key, key->value.string, MAX_KEY_LEN);
        entry->value = value;
        entry->next = NULL;

        *current = entry;
        current = &entry->next;

        free(key->value.string);
        free(key);

        skip_whitespace(json);
        if (**json == ',') (*json)++; // Skip ',' if exists
        skip_whitespace(json);
    }

    (*json)++; // Skip '}'
    
    JsonValue *json_object = malloc(sizeof(JsonValue));
    json_object->type = JSON_OBJECT;
    json_object->value.object = head;

    return json_object;
}

// Function to parse a JSON array
JsonValue *parse_array(const char **json) {
    // Define similar to parse_object, handling an array of values
    // Using the same logic as JSON_OBJECT but for array structure
    return NULL; // Placeholder
}

// Function to parse a JSON string
JsonValue *parse_string(const char **json) {
    (*json)++; // Skip '"'
    char buffer[MAX_BUFFER];
    size_t index = 0;

    while (**json != '"') {
        if (**json == '\\') {
            (*json)++;
            if (**json == 'n') buffer[index++] = '\n';
            else if (**json == 't') buffer[index++] = '\t';
            else buffer[index++] = **json;
        } else {
            buffer[index++] = **json;
        }
        (*json)++;
    }
    
    (*json)++; // Skip the closing '"'
    buffer[index] = '\0';

    JsonValue *json_string = malloc(sizeof(JsonValue));
    json_string->type = JSON_STRING;
    json_string->value.string = strdup(buffer);

    return json_string;
}

// Function to parse a JSON number
JsonValue *parse_number(const char **json) {
    char *end;
    double number = strtod(*json, &end);
    if (end == *json) return NULL; // No conversion could be performed
    *json = end;

    JsonValue *json_number = malloc(sizeof(JsonValue));
    json_number->type = JSON_NUMBER;
    json_number->value.number = number;

    return json_number;
}

// Function to parse JSON true
JsonValue *parse_true(const char **json) {
    *json += 4; // Move past "true"
    JsonValue *json_true = malloc(sizeof(JsonValue));
    json_true->type = JSON_TRUE;
    json_true->value.boolean = 1;
    return json_true;
}

// Function to parse JSON false
JsonValue *parse_false(const char **json) {
    *json += 5; // Move past "false"
    JsonValue *json_false = malloc(sizeof(JsonValue));
    json_false->type = JSON_FALSE;
    json_false->value.boolean = 0;
    return json_false;
}

// Function to parse JSON null
JsonValue *parse_null(const char **json) {
    *json += 4; // Move past "null"
    JsonValue *json_null = malloc(sizeof(JsonValue));
    json_null->type = JSON_NULL;
    return json_null;
}

// Function to skip white spaces in JSON
void skip_whitespace(const char **json) {
    while (isspace(**json) && **json != '\0') {
        (*json)++;
    }
}

// Freeing the JSON object
void free_json(JsonValue *json) {
    if (json == NULL) return;
    if (json->type == JSON_STRING) {
        free(json->value.string);
    } else if (json->type == JSON_OBJECT) {
        HashMap *current = json->value.object;
        while (current) {
            free_json(current->value);
            current = current->next;
        }
        free(json->value.object);
    } else if (json->type == JSON_ARRAY) {
        // Free array items
    }
    free(json);
}

// Function to print JSON with indentation
void print_json(const JsonValue *json, int indent) {
    if (json == NULL) return;
    for (int i = 0; i < indent; i++) printf("  ");
    
    switch (json->type) {
        case JSON_NULL:
            printf("null\n");
            break;
        case JSON_TRUE:
            printf("true\n");
            break;
        case JSON_FALSE:
            printf("false\n");
            break;
        case JSON_NUMBER:
            printf("%g\n", json->value.number);
            break;
        case JSON_STRING:
            printf("\"%s\"\n", json->value.string);
            break;
        case JSON_OBJECT:
            printf("{\n");
            HashMap *current = json->value.object;
            while (current) {
                print_json(parse_string((const char **)&current->key), indent + 1);
                printf(": ");
                print_json(current->value, indent + 1);
                current = current->next;
                if (current) printf(",\n");
            }
            printf("\n");
            for (int i = 0; i < indent; i++) printf("  ");
            printf("}\n");
            break;
        case JSON_ARRAY:
            // Similar print logic for arrays
            break;
    }
}