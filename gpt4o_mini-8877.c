//GPT-4o-mini DATASET v1.0 Category: Building a JSON Parser ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_JSON_SIZE 4096

typedef enum {
    JSON_NULL,
    JSON_BOOL,
    JSON_NUMBER,
    JSON_STRING,
    JSON_OBJECT,
    JSON_ARRAY
} JsonType;

typedef struct {
    JsonType type;
    char *key;
    union {
        int boolean;
        double number;
        char *string;
        struct JsonObject *object;
        struct JsonArray *array;
    } value;
} JsonElement;

typedef struct JsonObject {
    JsonElement *elements;
    size_t count;
} JsonObject;

typedef struct JsonArray {
    JsonElement *elements;
    size_t count;
} JsonArray;

void parseWhitespace(const char **json) {
    while (isspace(**json)) (*json)++;
}

JsonElement parseJsonValue(const char **json);

JsonObject parseJsonObject(const char **json) {
    JsonObject jsonObject;
    jsonObject.elements = malloc(sizeof(JsonElement) * 10); // Start with room for 10 elements
    jsonObject.count = 0;

    parseWhitespace(json);
    if (**json != '{') {
        fprintf(stderr, "Expected '{' at the beginning of object\n");
        exit(EXIT_FAILURE);
    }
    (*json)++; // Consume '{'

    while (1) {
        parseWhitespace(json);
        if (**json == '}') break; // End of object

        JsonElement element;
        element.key = parseJsonValue(json).value.string; // Parse key

        parseWhitespace(json);
        if (**json != ':') {
            fprintf(stderr, "Expected ':' after key\n");
            exit(EXIT_FAILURE);
        }
        (*json)++; // Consume ':'

        element = parseJsonValue(json); // Parse value
        jsonObject.elements[jsonObject.count++] = element;

        parseWhitespace(json);
        if (**json == '}') break; // End of object

        if (**json != ',') {
            fprintf(stderr, "Expected ',' or '}'\n");
            exit(EXIT_FAILURE);
        }
        (*json)++; // Consume ','
    }
    (*json)++; // Consume '}'
    return jsonObject;
}

JsonElement parseJsonValue(const char **json) {
    JsonElement element;
    parseWhitespace(json);
    
    if (**json == 'n') {
        (*json) += 4; // Skip "null"
        element.type = JSON_NULL;
    } else if (**json == 't' || **json == 'f') {
        element.type = JSON_BOOL;
        element.value.boolean = (**json == 't') ? 1 : 0;
        (*json) += ((*json)[0] == 't') ? 4 : 5; // Skip "true" or "false"
    } else if (isdigit(**json) || **json == '-') {
        element.type = JSON_NUMBER;
        element.value.number = strtod(*json, (char **)json);
    } else if (**json == '"') {
        (*json)++; // Skip '"'
        char *start = (char *)*json;
        while (**json != '"') (*json)++; // Find the end of the string
        size_t length = *json - start;
        element.type = JSON_STRING;
        element.value.string = malloc(length + 1);
        strncpy(element.value.string, start, length);
        element.value.string[length] = '\0';
        (*json)++; // Skip '"'
    } else if (**json == '{') {
        element.type = JSON_OBJECT;
        element.value.object = malloc(sizeof(JsonObject));
        *element.value.object = parseJsonObject(json);
    } else {
        // Array parsing can be added here
        fprintf(stderr, "Unexpected character: %c\n", **json);
        exit(EXIT_FAILURE);
    }
    
    return element;
}

void freeJsonObject(JsonObject *object) {
    for (size_t i = 0; i < object->count; i++) {
        JsonElement element = object->elements[i];
        if (element.type == JSON_STRING) {
            free(element.value.string);
        } else if (element.type == JSON_OBJECT) {
            freeJsonObject(element.value.object);
            free(element.value.object); // Free object memory
        }
    }
    free(object->elements);
}

int main() {
    char json[MAX_JSON_SIZE];
    printf("Enter JSON data (input must end with a newline):\n");
    fgets(json, sizeof(json), stdin);

    const char *jsonParser = json;
    JsonObject jsonObject = parseJsonObject(&jsonParser);

    // Output the parsed data
    printf("Parsed JSON Object has %zu elements.\n", jsonObject.count);

    // Free allocated memory
    freeJsonObject(&jsonObject);
    return 0;
}