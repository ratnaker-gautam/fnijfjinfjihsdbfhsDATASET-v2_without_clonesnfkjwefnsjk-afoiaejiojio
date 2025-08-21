//GPT-4o-mini DATASET v1.0 Category: Building a JSON Parser ; Style: relaxed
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
    int count;
} JsonObject;

void initJsonObject(JsonObject *jsonObj) {
    jsonObj->count = 0;
}

int isWhitespace(char c) {
    return c == ' ' || c == '\n' || c == '\r' || c == '\t';
}

void trimWhitespace(char *str) {
    char *end;
    while (isWhitespace((unsigned char)*str)) str++;
    if (*str == 0) return;
    end = str + strlen(str) - 1;
    while (end > str && isWhitespace((unsigned char)*end)) end--;
    *(end + 1) = 0;
}

void parseJson(const char *jsonString, JsonObject *jsonObj) {
    const char *ptr = jsonString;
    char key[MAX_KEY_SIZE];
    char value[MAX_VALUE_SIZE];

    while (*ptr) {
        while (*ptr && isWhitespace(*ptr)) ptr++;

        if (*ptr == '"') {
            ptr++;
            char *keyPtr = key;
            while (*ptr && *ptr != '"') {
                *keyPtr++ = *ptr++;
            }
            *keyPtr = '\0';
            ptr++; // move past the closing quote

            while (*ptr && isWhitespace(*ptr)) ptr++;

            if (*ptr == ':') {
                ptr++; // move past the ':'

                while (*ptr && isWhitespace(*ptr)) ptr++;

                if (*ptr == '"') {
                    ptr++;
                    char *valuePtr = value;
                    while (*ptr && *ptr != '"') {
                        *valuePtr++ = *ptr++;
                    }
                    *valuePtr = '\0';
                    ptr++; // move past the closing quote
                } else {
                    // If the value is not a string, it could be a number or boolean.
                    char *valuePtr = value;
                    while (*ptr && !isWhitespace(*ptr) && *ptr != ',' && *ptr != '}') {
                        *valuePtr++ = *ptr++;
                    }
                    *valuePtr = '\0';
                }

                // Add the key-value pair to json object
                strcpy(jsonObj->pairs[jsonObj->count].key, key);
                strcpy(jsonObj->pairs[jsonObj->count].value, value);
                jsonObj->count++;
            }
        }
        
        // Move past the comma if necessary
        while (*ptr && (*ptr == ',' || isWhitespace(*ptr))) ptr++;
        
        if (*ptr == '}') {
            break; // End of object
        }
    }
}

void printJsonObject(const JsonObject *jsonObj) {
    printf("{\n");
    for (int i = 0; i < jsonObj->count; i++) {
        printf("  \"%s\": \"%s\"%s\n", jsonObj->pairs[i].key, jsonObj->pairs[i].value, i == jsonObj->count - 1 ? "" : ",");
    }
    printf("}\n");
}

int main() {
    const char *jsonData = "{\"name\":\"John\", \"age\":\"30\", \"city\":\"New York\"}";
    
    JsonObject jsonObj;
    initJsonObject(&jsonObj);
    
    parseJson(jsonData, &jsonObj);
    
    printf("Parsed JSON Object:\n");
    printJsonObject(&jsonObj);

    return 0;
}