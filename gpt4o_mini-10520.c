//GPT-4o-mini DATASET v1.0 Category: Building a JSON Parser ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_BUFFER_SIZE 1024
#define MAX_KEY_SIZE 256
#define MAX_VALUE_SIZE 256

typedef enum {
    JSON_TYPE_OBJECT,
    JSON_TYPE_ARRAY,
    JSON_TYPE_STRING,
    JSON_TYPE_NUMBER,
    JSON_TYPE_BOOLEAN,
    JSON_TYPE_NULL
} JsonType;

typedef struct JsonNode {
    JsonType type;
    char key[MAX_KEY_SIZE];
    union {
        char stringValue[MAX_VALUE_SIZE];
        double numberValue;
        int booleanValue; // 1 for true, 0 for false
    } value;
    struct JsonNode *next; // for key-value pairs in objects
    struct JsonNode *children; // for arrays and nested objects
} JsonNode;

JsonNode* createJsonNode(JsonType type, const char* key) {
    JsonNode *node = (JsonNode*)malloc(sizeof(JsonNode));
    if (!node) {
        perror("Failed to create JSON node");
        exit(EXIT_FAILURE);
    }
    node->type = type;
    if (key) {
        strncpy(node->key, key, MAX_KEY_SIZE);
        node->key[MAX_KEY_SIZE - 1] = '\0'; // Ensure null termination
    }
    node->next = NULL;
    node->children = NULL;
    return node;
}

void freeJsonNode(JsonNode *node) {
    if (node) {
        freeJsonNode(node->children);
        freeJsonNode(node->next);
        free(node);
    }
}

char* trimWhitespace(char *str) {
    while (isspace((unsigned char)*str)) str++;
    return str;
}

int parseString(const char **json, char *output) {
    const char *start = ++(*json);
    while (**json && **json != '\"') {
        if (**json == '\\') (*json)++; // Skip the escape character
        (*json)++;
    }
    size_t length = *json - start;
    strncpy(output, start, length);
    output[length] = '\0';
    if (**json == '\"') (*json)++; // Move past closing quote
    return length;
}

double parseNumber(const char **json) {
    char buffer[MAX_VALUE_SIZE];
    const char *start = *json;
    while (isdigit(**json) || **json == '.' || **json == '-' || **json == 'e' || **json == 'E') {
        (*json)++;
    }
    size_t length = *json - start;
    strncpy(buffer, start, length);
    buffer[length] = '\0';
    return atof(buffer);
}

int parseBoolean(const char **json) {
    if (strncmp(*json, "true", 4) == 0) {
        *json += 4;
        return 1; // true
    } else if (strncmp(*json, "false", 5) == 0) {
        *json += 5;
        return 0; // false
    }
    return -1; // Indicates an error
}

void parseNull(const char **json) {
    if (strncmp(*json, "null", 4) == 0) {
        *json += 4;
    }
}

JsonNode* parseJson(const char **json) {
    // Expecting either object or array
    JsonNode *root = NULL;
    JsonNode **current = &root;

    if (**json == '{') {
        (*json)++;
        while (**json) {
            *json = trimWhitespace((char *)*json);
            if (**json == '}') {
                (*json)++;
                break;
            }
            char key[MAX_KEY_SIZE];
            if (**json == '\"') {
                parseString(json, key);
                *current = createJsonNode(JSON_TYPE_STRING, key);
                (*current)->value.stringValue[0] = '\0'; // Initialize string value
            }
            *json = trimWhitespace((char *)*json);
            if (**json == ':') (*json)++;
            *json = trimWhitespace((char *)*json);
            if (**json == '\"') {
                parseString(json, (*current)->value.stringValue);
            } else if (isdigit(**json) || **json == '-') {
                (*current)->type = JSON_TYPE_NUMBER;
                (*current)->value.numberValue = parseNumber(json);
            } else if (**json == 't' || **json == 'f') {
                (*current)->type = JSON_TYPE_BOOLEAN;
                (*current)->value.booleanValue = parseBoolean(json);
            } else if (**json == 'n') {
                parseNull(json);
                (*current)->type = JSON_TYPE_NULL;
            }
            *current = &((*current)->next);
            *json = trimWhitespace((char *)*json);
            if (**json == ',') (*json)++;
        }
    } else if (**json == '[') {
        (*json)++;
        while (**json) {
            *json = trimWhitespace((char *)*json);
            if (**json == ']') {
                (*json)++;
                break;
            }
            JsonNode *item = parseJson(json);
            item->next = NULL;
            if (!root) {
                root = item;
                current = &root;
            } else {
                (*current)->next = item;
                current = &((*current)->next);
            }
            *json = trimWhitespace((char *)*json);
            if (**json == ',') (*json)++;
        }
    }
    return root;
}

void printJson(JsonNode *node, int level) {
    if (!node) return;
    
    for (int i = 0; i < level; i++) printf("  ");
    
    if (node->type == JSON_TYPE_STRING) {
        printf("\"%s\": \"%s\"\n", node->key, node->value.stringValue);
    } else if (node->type == JSON_TYPE_NUMBER) {
        printf("\"%s\": %lf\n", node->key, node->value.numberValue);
    } else if (node->type == JSON_TYPE_BOOLEAN) {
        printf("\"%s\": %s\n", node->key, node->value.booleanValue ? "true" : "false");
    } else if (node->type == JSON_TYPE_NULL) {
        printf("\"%s\": null\n", node->key);
    } else {
        printf("Unknown Type\n");
    }
    
    if (node->children) {
        printJson(node->children, level + 1);
    }
    
    printJson(node->next, level);
}

int main() {
    const char *jsonString = "{\"name\": \"John\", \"age\": 30, \"isStudent\": false, \"courses\": [\"Math\", \"English\"]}";
    const char *jsonPtr = jsonString;
    
    JsonNode *jsonTree = parseJson(&jsonPtr);
    printJson(jsonTree, 0);
    
    freeJsonNode(jsonTree);
    return 0;
}