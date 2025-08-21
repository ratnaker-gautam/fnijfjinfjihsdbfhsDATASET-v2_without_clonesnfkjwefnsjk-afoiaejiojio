//GPT-4o-mini DATASET v1.0 Category: Building a JSON Parser ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_OBJECTS 100
#define MAX_KEY_LENGTH 50
#define MAX_VALUE_LENGTH 100

typedef enum {
    JSON_STRING,
    JSON_NUMBER,
    JSON_OBJECT,
    JSON_ARRAY,
    JSON_BOOLEAN,
    JSON_NULL
} JsonValueType;

typedef struct JsonKeyValue {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
    JsonValueType type;
} JsonKeyValue;

typedef struct JsonObject {
    JsonKeyValue keyValue[MAX_OBJECTS];
    int count;
} JsonObject;

// Function to initialize a JsonObject
void initJsonObject(JsonObject *jsonObj) {
    jsonObj->count = 0;
}

// Function to add a key-value pair to the JsonObject
void addKeyValue(JsonObject *jsonObj, const char *key, const char *value, JsonValueType type) {
    if (jsonObj->count < MAX_OBJECTS) {
        strncpy(jsonObj->keyValue[jsonObj->count].key, key, MAX_KEY_LENGTH);
        strncpy(jsonObj->keyValue[jsonObj->count].value, value, MAX_VALUE_LENGTH);
        jsonObj->keyValue[jsonObj->count].type = type;
        jsonObj->count++;
    } else {
        printf("Error: Maximum number of key-value pairs reached!\n");
    }
}

// Function to parse a JSON string
void parseJson(const char *jsonString, JsonObject *jsonObj) {
    const char *p = jsonString;
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
    JsonValueType type;

    while (*p) {
        // Skip whitespace
        while (*p && (*p == ' ' || *p == '\n' || *p == '\t')) {
            p++;
        }

        // Check for key
        if (*p == '"') {
            p++;
            char *keyPtr = key;
            while (*p && *p != '"') {
                *keyPtr++ = *p++;
            }
            *keyPtr = '\0';
            p++; // Skip closing quote

            // Skip whitespace and expect colon
            while (*p && (*p == ' ' || *p == '\n' || *p == '\t')) {
                p++;
            }
            if (*p == ':') {
                p++; // Skip colon
            }

            // Skip whitespace and extract value
            while (*p && (*p == ' ' || *p == '\n' || *p == '\t')) {
                p++;
            }

            if (*p == '"') { // String value
                p++;
                char *valuePtr = value;
                while (*p && *p != '"') {
                    *valuePtr++ = *p++;
                }
                *valuePtr = '\0';
                p++; // Skip closing quote
                type = JSON_STRING;
            } else if (isdigit(*p) || (*p == '-')) { // Number value
                char *valuePtr = value;
                while (isdigit(*p) || *p == '.' || *p == '-') {
                    *valuePtr++ = *p++;
                }
                *valuePtr = '\0';
                type = JSON_NUMBER;
            } else if (*p == 't' || *p == 'f') { // Boolean value
                if (strncmp(p, "true", 4) == 0) {
                    strncpy(value, "true", MAX_VALUE_LENGTH);
                    value[4] = '\0';
                    p += 4;
                    type = JSON_BOOLEAN;
                } else if (strncmp(p, "false", 5) == 0) {
                    strncpy(value, "false", MAX_VALUE_LENGTH);
                    value[5] = '\0';
                    p += 5;
                    type = JSON_BOOLEAN;
                } else {
                    continue; // skip
                }
            } else if (*p == 'n') { // Null value
                strncpy(value, "null", MAX_VALUE_LENGTH);
                value[4] = '\0';
                p += 4;
                type = JSON_NULL;
            } else {
                printf("Unexpected character: %c\n", *p);
                return;
            }

            // Add the parsed key-value pair to the JSON object
            addKeyValue(jsonObj, key, value, type);
        }
    }
}

// Function to print the JSON object
void printJsonObject(const JsonObject *jsonObj) {
    printf("{\n");
    for (int i = 0; i < jsonObj->count; i++) {
        printf("  \"%s\": ", jsonObj->keyValue[i].key);
        if (jsonObj->keyValue[i].type == JSON_STRING) {
            printf("\"%s\"", jsonObj->keyValue[i].value);
        } else if (jsonObj->keyValue[i].type == JSON_NUMBER) {
            printf("%s", jsonObj->keyValue[i].value);
        } else if (jsonObj->keyValue[i].type == JSON_BOOLEAN || jsonObj->keyValue[i].type == JSON_NULL) {
            printf("%s", jsonObj->keyValue[i].value);
        }
        if (i < jsonObj->count - 1) {
            printf(",");
        }
        printf("\n");
    }
    printf("}\n");
}

int main() {
    JsonObject jsonObj;
    initJsonObject(&jsonObj);

    const char *jsonString = "{\"name\": \"John Doe\", \"age\": 30, \"is_student\": false, \"courses\": null}";

    parseJson(jsonString, &jsonObj);
    printJsonObject(&jsonObj);

    return 0;
}