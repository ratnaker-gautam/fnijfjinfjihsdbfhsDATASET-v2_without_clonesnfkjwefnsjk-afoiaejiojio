//Gemma-7B DATASET v1.0 Category: Building a JSON Parser ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 512

typedef struct JSONParser {
    char **buffer;
    int size;
    int pos;
    struct JSONParser *next;
} JSONParser;

JSONParser *parseJSON(char *jsonStr) {
    JSONParser *parser = NULL;
    int len = strlen(jsonStr);
    parser = malloc(sizeof(JSONParser));
    parser->buffer = malloc(MAX_BUFFER_SIZE);
    parser->size = MAX_BUFFER_SIZE;
    parser->pos = 0;
    parser->next = NULL;

    // Copy the JSON string into the parser's buffer
    strncpy(parser->buffer, jsonStr, len);

    // Parse the JSON string
    parseJSONRecursive(parser);

    return parser;
}

void parseJSONRecursive(JSONParser *parser) {
    int i, state = 0, foundKey = 0;
    char key[MAX_BUFFER_SIZE], value[MAX_BUFFER_SIZE];

    // Loop over the JSON string
    for (i = parser->pos; i < strlen(parser->buffer); i++) {
        // Check for key-value pair
        if (parser->buffer[i] == '"') {
            foundKey = 1;
            key[0] = '\0';
            i++;
            while (parser->buffer[i] != '"') {
                key[i - parser->pos] = parser->buffer[i];
                i++;
            }
            key[i - parser->pos] = '\0';
        }

        // Check for value
        if (foundKey && parser->buffer[i] == ':') {
            value[0] = '\0';
            i++;
            while (parser->buffer[i] != ',') {
                value[i - parser->pos] = parser->buffer[i];
                i++;
            }
            value[i - parser->pos] = '\0';

            // Process the key-value pair
            printf("Key: %s, Value: %s\n", key, value);
            foundKey = 0;
        }

        // Increment the parser's position
        parser->pos++;
    }

    // Free the parser's memory
    free(parser->buffer);
    free(parser);
}

int main() {
    char jsonStr[] = "{ 'name': 'John Doe', 'age': 30 }";
    JSONParser *parser = parseJSON(jsonStr);

    return 0;
}