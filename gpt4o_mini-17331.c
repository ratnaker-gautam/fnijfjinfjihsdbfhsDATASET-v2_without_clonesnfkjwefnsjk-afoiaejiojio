//GPT-4o-mini DATASET v1.0 Category: Building a JSON Parser ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LENGTH 128
#define MAX_VALUE_LENGTH 256
#define INITIAL_SIZE 10

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} KeyValuePair;

typedef struct {
    KeyValuePair *pairs;
    size_t size;
    size_t capacity;
} JsonObject;

JsonObject* createJsonObject() {
    JsonObject *jsonObj = malloc(sizeof(JsonObject));
    jsonObj->pairs = malloc(INITIAL_SIZE * sizeof(KeyValuePair));
    jsonObj->size = 0;
    jsonObj->capacity = INITIAL_SIZE;
    return jsonObj;
}

void freeJsonObject(JsonObject *jsonObj) {
    free(jsonObj->pairs);
    free(jsonObj);
}

void expandJsonObject(JsonObject *jsonObj) {
    jsonObj->capacity *= 2;
    jsonObj->pairs = realloc(jsonObj->pairs, jsonObj->capacity * sizeof(KeyValuePair));
}

void trimWhitespace(char *str) {
    char *end;

    while (isspace((unsigned char)*str)) str++;

    if (*str == 0) return;

    end = str + strlen(str) - 1;
    while (end > str && isspace((unsigned char)*end)) end--;

    *(end + 1) = 0;
}

void parseJsonPair(JsonObject *jsonObj, char *pair) {
    char *delimiter = strchr(pair, ':');
    if (delimiter) {
        *delimiter = '\0';
        trimWhitespace(pair);
        trimWhitespace(delimiter + 1);
        
        strncpy(jsonObj->pairs[jsonObj->size].key, pair, MAX_KEY_LENGTH - 1);
        strncpy(jsonObj->pairs[jsonObj->size].value, delimiter + 1, MAX_VALUE_LENGTH - 1);
        
        jsonObj->size++;
        if (jsonObj->size >= jsonObj->capacity) {
            expandJsonObject(jsonObj);
        }
    }
}

void parseJson(const char *jsonString, JsonObject *jsonObj) {
    char *jsonCopy = strdup(jsonString);
    char *pair = strtok(jsonCopy, ",");
    
    while (pair) {
        parseJsonPair(jsonObj, pair);
        pair = strtok(NULL, ",");
    }

    free(jsonCopy);
}

void printJsonObject(JsonObject *jsonObj) {
    for (size_t i = 0; i < jsonObj->size; i++) {
        printf("Key: '%s', Value: '%s'\n", jsonObj->pairs[i].key, jsonObj->pairs[i].value);
    }
}

int main() {
    const char *jsonString = "{\"name\":\"John Doe\", \"age\":\"30\", \"city\":\"New York\"}";
    
    // Remove the surrounding curly braces
    char jsonBody[MAX_VALUE_LENGTH];
    strncpy(jsonBody, jsonString + 1, strlen(jsonString) - 2);
    jsonBody[strlen(jsonString) - 2] = '\0';

    JsonObject *jsonObj = createJsonObject();
    parseJson(jsonBody, jsonObj);
    printJsonObject(jsonObj);
    
    freeJsonObject(jsonObj);
    
    return 0;
}