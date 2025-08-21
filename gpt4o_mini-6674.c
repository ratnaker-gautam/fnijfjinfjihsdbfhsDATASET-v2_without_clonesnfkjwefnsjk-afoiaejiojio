//GPT-4o-mini DATASET v1.0 Category: Building a JSON Parser ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_JSON_SIZE 4096
#define MAX_TOKEN_SIZE 256

typedef enum {
    JSON_STRING,
    JSON_NUMBER,
    JSON_OBJECT,
    JSON_ARRAY,
    JSON_BOOLEAN,
    JSON_NULL,
    JSON_UNKNOWN
} JsonType;

typedef struct JsonNode {
    JsonType type;
    char key[MAX_TOKEN_SIZE];
    union {
        char stringValue[MAX_TOKEN_SIZE];
        double numberValue;
        struct JsonNode *children;  // For nested objects or arrays
    } value;
    struct JsonNode *next;  // For linked list of elements
} JsonNode;

typedef struct {
    char *jsonString;
    size_t index;
} JsonParser;

// Function to skip whitespace characters
void skipWhitespace(JsonParser *parser) {
    while (isspace(parser->jsonString[parser->index])) {
        parser->index++;
    }
}

// Function to parse a JSON string
char *parseString(JsonParser *parser) {
    if (parser->jsonString[parser->index] != '"') {
        return NULL;
    }
    parser->index++;  // Skip opening quote
    char *start = parser->jsonString + parser->index;

    while (parser->jsonString[parser->index] != '"' && parser->index < MAX_JSON_SIZE) {
        if (parser->jsonString[parser->index] == '\\') {
            parser->index++;  // Skip escape character
        }
        parser->index++;
    }

    if (parser->jsonString[parser->index] == '"') {
        size_t length = (parser->jsonString + parser->index) - start;
        char *result = (char *) malloc(length + 1);
        strncpy(result, start, length);
        result[length] = '\0';  // Null-terminate the string
        parser->index++;  // Skip closing quote
        return result;
    }
    return NULL;  // Invalid string
}

// Function to parse a JSON number
double parseNumber(JsonParser *parser) {
    char *endPtr;
    double number = strtod(parser->jsonString + parser->index, &endPtr);
    parser->index = endPtr - parser->jsonString;  // Update index to the end of number
    return number;
}

// Function to create a new JSON node
JsonNode *newJsonNode(JsonType type) {
    JsonNode *node = (JsonNode *)malloc(sizeof(JsonNode));
    node->type = type;
    node->next = NULL;
    return node;
}

// Function to parse JSON object
JsonNode *parseObject(JsonParser *parser) {
    JsonNode *head = NULL;
    JsonNode *tail = NULL;

    parser->index++;  // Skip opening brace '{'
    skipWhitespace(parser);

    while (parser->jsonString[parser->index] != '}' && parser->index < MAX_JSON_SIZE) {
        JsonNode *node = newJsonNode(JSON_UNKNOWN);

        char *key = parseString(parser);
        if (key == NULL) {
            free(node);
            return NULL;  // Error
        }
        strcpy(node->key, key);
        free(key);

        skipWhitespace(parser);
        if (parser->jsonString[parser->index] != ':') {
            free(node);
            return NULL;  // Error
        }
        parser->index++;  // Skip colon
        skipWhitespace(parser);

        // Determine the type of value
        JsonType valueType = JSON_UNKNOWN;
        if (parser->jsonString[parser->index] == '"') {
            valueType = JSON_STRING;
            char *stringValue = parseString(parser);
            strcpy(node->value.stringValue, stringValue);
            free(stringValue);
        } else if (isdigit(parser->jsonString[parser->index]) || parser->jsonString[parser->index] == '-') {
            valueType = JSON_NUMBER;
            node->value.numberValue = parseNumber(parser);
        }

        // Add the node to the linked list
        if (head == NULL) {
            head = tail = node;
        } else {
            tail->next = node;
            tail = node;
        }

        skipWhitespace(parser);
        if (parser->jsonString[parser->index] == ',') {
            parser->index++;  // Skip comma
        } else if (parser->jsonString[parser->index] == '}') {
            break;  // End of object
        }
        skipWhitespace(parser);
    }

    parser->index++;  // Skip closing brace '}'
    return head;  // Return the linked list of JSON nodes
}

// Function to print JSON nodes for debugging
void printJsonNode(JsonNode *node) {
    while (node) {
        printf("Key: \"%s\", Type: %d", node->key, node->type);
        if (node->type == JSON_STRING) {
            printf(", Value: \"%s\"\n", node->value.stringValue);
        } else if (node->type == JSON_NUMBER) {
            printf(", Value: %f\n", node->value.numberValue);
        } else {
            printf("\n");
        }
        node = node->next;
    }
}

int main() {
    const char *jsonText = "{\"name\":\"John\", \"age\":30, \"city\":\"New York\"}";
    
    JsonParser parser;
    parser.jsonString = strdup(jsonText);
    parser.index = 0;

    skipWhitespace(&parser);
    
    JsonNode *parsedJson = parseObject(&parser);
    
    if (parsedJson) {
        printJsonNode(parsedJson);
    } else {
        printf("Failed to parse JSON!\n");
    }

    // Free allocated memory (not shown here for simplicity)
    free(parser.jsonString);
    return 0;
}