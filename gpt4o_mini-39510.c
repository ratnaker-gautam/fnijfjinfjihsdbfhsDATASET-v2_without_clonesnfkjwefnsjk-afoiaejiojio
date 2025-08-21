//GPT-4o-mini DATASET v1.0 Category: Building a JSON Parser ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LENGTH 256
#define MAX_VALUE_LENGTH 1024
#define MAX_PAIRS 100

typedef enum {
    JSON_NULL,
    JSON_STRING,
    JSON_NUMBER,
    JSON_OBJECT,
    JSON_ARRAY,
    JSON_BOOLEAN
} JsonType;

typedef struct JsonValue {
    JsonType type;
    char key[MAX_KEY_LENGTH];
    union {
        char strValue[MAX_VALUE_LENGTH];
        double numValue;
        int boolValue; // 0 for false, 1 for true
        struct JsonValue *child; // Treated as linked list of JsonValue
    } value;
    struct JsonValue *next; // Pointer to the next key-value pair
} JsonValue;

// Function Declarations
JsonValue *parseJson(const char *input);
void freeJson(JsonValue *json);
void printJson(JsonValue *json, int indent);

// Main function
int main() {
    const char *jsonString = "{\"name\": \"John\", \"age\": 30, \"isStudent\": false, \"courses\": [\"Math\", \"Science\"]}";

    JsonValue *jsonValue = parseJson(jsonString);
    if (jsonValue) {
        printJson(jsonValue, 0);
        freeJson(jsonValue);
    } else {
        printf("Failed to parse JSON.\n");
    }
    
    return 0;
}

// JSON Parsing Implementation
JsonValue *createValue(JsonType type, const char *key) {
    JsonValue *newValue = (JsonValue *)malloc(sizeof(JsonValue));
    newValue->type = type;
    strcpy(newValue->key, key);
    newValue->next = NULL;
    return newValue;
}

void trimWhitespace(const char **ptr) {
    while (isspace(**ptr)) (*ptr)++;
}

JsonValue *parseValue(const char **ptr);
JsonValue *parseObject(const char **ptr);
JsonValue *parseArray(const char **ptr);

JsonValue *parseJson(const char *input) {
    const char *ptr = input;
    trimWhitespace(&ptr);

    // Only handle root level for simplicity
    if (*ptr == '{') {
        return parseObject(&ptr);
    }
    return NULL;
}

JsonValue *parseObject(const char **ptr) {
    JsonValue *root = NULL;
    JsonValue *last = NULL;

    (*ptr)++; // Skip '{'
    trimWhitespace(ptr);

    while (**ptr != '}') {
        char key[MAX_KEY_LENGTH];
        JsonValue *value;

        // Read key
        if (**ptr == '"') {
            (*ptr)++;
            char *keyPtr = key;
            while (**ptr != '"' && **ptr != '\0') {
                *keyPtr++ = **ptr;
                (*ptr)++;
            }
            *keyPtr = '\0';
            (*ptr)++; // Skip '"'
            trimWhitespace(ptr);
            (*ptr)++; // Skip ':'
            trimWhitespace(ptr);
        }
        
        // Read value
        value = parseValue(ptr);
        if (value) {
            JsonValue *newPair = createValue(value->type, key);
            newPair->value = value->value;
            newPair->next = NULL;

            if (!root) {
                root = newPair;
            } else {
                last->next = newPair;
            }
            last = newPair;

            trimWhitespace(ptr);

            // Check for a possible trailing comma
            if (**ptr == ',') {
                (*ptr)++; // Skip ','
                trimWhitespace(ptr);
            }
        }
    }
    (*ptr)++; // Skip '}'

    return root;
}

JsonValue *parseArray(const char **ptr) {
    // Similar to parseObject but for arrays
    return NULL; // Not implemented for simplicity
}

JsonValue *parseValue(const char **ptr) {
    trimWhitespace(ptr);
    JsonValue *value = NULL;

    if (**ptr == '"') { // String
        (*ptr)++;
        value = createValue(JSON_STRING, "");
        char *valPtr = value->value.strValue;
        while (**ptr != '"' && **ptr != '\0') {
            *valPtr++ = **ptr;
            (*ptr)++;
        }
        *valPtr = '\0';
        (*ptr)++; // Skip '"'
    } else if (isdigit(**ptr) || **ptr == '-') { // Number
        value = createValue(JSON_NUMBER, "");
        value->value.numValue = strtod(*ptr, (char **)ptr);
    } else if (**ptr == 't' || **ptr == 'f') { // Boolean
        value = createValue(JSON_BOOLEAN, "");
        if (**ptr == 't') {
            value->value.boolValue = 1;
            *ptr += 4; // "true"
        } else {
            value->value.boolValue = 0;
            *ptr += 5; // "false"
        }
    } else if (**ptr == 'n') { // Null
        value = createValue(JSON_NULL, "");
        *ptr += 4; // "null"
    }

    return value;
}

void printJson(JsonValue *json, int indent) {
    JsonValue *current = json;
    while (current) {
        for (int i = 0; i < indent; i++) printf("  ");
        printf("\"%s\": ", current->key);
        switch (current->type) {
            case JSON_STRING:
                printf("\"%s\"", current->value.strValue);
                break;
            case JSON_NUMBER:
                printf("%f", current->value.numValue);
                break;
            case JSON_BOOLEAN:
                printf(current->value.boolValue ? "true" : "false");
                break;
            case JSON_NULL:
                printf("null");
                break;
            default:
                printf("Unknown");
                break;
        }
        printf(",\n");
        current = current->next;
    }
}

void freeJson(JsonValue *json) {
    while (json) {
        JsonValue *next = json->next;
        free(json);
        json = next;
    }
}