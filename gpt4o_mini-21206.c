//GPT-4o-mini DATASET v1.0 Category: Building a JSON Parser ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_JSON_SIZE 1024
#define MAX_KEY_SIZE 256

typedef struct JsonValue {
    char key[MAX_KEY_SIZE];
    char value[MAX_JSON_SIZE];
    struct JsonValue *next;
} JsonValue;

JsonValue* createJsonValue(const char* key, const char* value) {
    JsonValue* newValue = (JsonValue*)malloc(sizeof(JsonValue));
    if (!newValue) {
        fprintf(stderr, "Memory allocation failed!\n");
        exit(EXIT_FAILURE);
    }
    strncpy(newValue->key, key, MAX_KEY_SIZE);
    strncpy(newValue->value, value, MAX_JSON_SIZE);
    newValue->next = NULL;
    return newValue;
}

void freeJsonValue(JsonValue* value) {
    while (value) {
        JsonValue* temp = value;
        value = value->next;
        free(temp);
    }
}

void parseJson(const char* jsonString, JsonValue** head) {
    const char* p = jsonString;
    char key[MAX_KEY_SIZE] = {0};
    char value[MAX_JSON_SIZE] = {0};
    int inString = 0;
    int keyIndex = 0, valueIndex = 0;

    while (*p) {
        if (*p == '"' && (p == jsonString || *(p - 1) != '\\')) {
            inString = !inString;
            p++;
            continue;
        }

        if (inString) {
            if (keyIndex && !valueIndex && *p == ':') {
                p++;
                continue;
            }

            if (keyIndex && (*p == ',' || *p == '}')) {
                value[valueIndex] = '\0';
                JsonValue* newValue = createJsonValue(key, value);
                newValue->next = *head;
                *head = newValue;

                keyIndex = 0;
                valueIndex = 0;
                memset(key, 0, MAX_KEY_SIZE);
                memset(value, 0, MAX_JSON_SIZE);
                p++;
                continue;
            }

            if (keyIndex < MAX_KEY_SIZE - 1 && !valueIndex) {
                key[keyIndex++] = *p;
            } else if (valueIndex < MAX_JSON_SIZE - 1) {
                value[valueIndex++] = *p;
            }
            p++;
        } else {
            p++;
        }
    }
}

void printJson(JsonValue* json) {
    while (json) {
        printf("%s : %s\n", json->key, json->value);
        json = json->next;
    }
}

int main() {
    const char* jsonString = "{\"name\":\"John Doe\",\"age\":\"30\",\"city\":\"New York\"}";
    JsonValue* jsonValues = NULL;

    printf("Parsing JSON: %s\n", jsonString);
    parseJson(jsonString, &jsonValues);
    
    printf("\nParsed JSON values:\n");
    printJson(jsonValues);

    freeJsonValue(jsonValues);
    return 0;
}