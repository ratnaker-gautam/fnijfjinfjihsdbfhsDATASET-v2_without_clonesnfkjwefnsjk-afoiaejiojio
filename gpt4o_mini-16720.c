//GPT-4o-mini DATASET v1.0 Category: Building a JSON Parser ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct JSONValue {
    char *key;
    char *value;
    struct JSONValue *next;
} JSONValue;

typedef struct JSONObject {
    JSONValue *head;
} JSONObject;

void initJSONObject(JSONObject *obj) {
    obj->head = NULL;
}

char *trimWhitespace(char *str) {
    char *end;
    while (isspace((unsigned char)*str)) str++;
    if (*str == 0) return str;
    end = str + strlen(str) - 1;
    while (end > str && isspace((unsigned char)*end)) end--;
    *(end + 1) = 0;
    return str;
}

JSONValue *createJSONValue(char *key, char *value) {
    JSONValue *newValue = (JSONValue *)malloc(sizeof(JSONValue));
    newValue->key = strdup(key);
    newValue->value = strdup(value);
    newValue->next = NULL;
    return newValue;
}

void addJSONValue(JSONObject *obj, char *key, char *value) {
    JSONValue *newValue = createJSONValue(key, value);
    newValue->next = obj->head;
    obj->head = newValue;
}

void freeJSONValue(JSONValue *value) {
    if (value) {
        free(value->key);
        free(value->value);
        free(value);
    }
}

void freeJSONObject(JSONObject *obj) {
    JSONValue *current = obj->head;
    JSONValue *next;
    while (current != NULL) {
        next = current->next;
        freeJSONValue(current);
        current = next;
    }
    obj->head = NULL;
}

void parseJSON(const char *jsonStr, JSONObject *obj) {
    const char *ptr = jsonStr;
    char key[256], value[256];
    while (*ptr) {
        ptr += strspn(ptr, " \t\n\r");
        if (*ptr == '{') {
            ptr++;
            continue;
        }
        if (*ptr == '}') {
            ptr++;
            break;
        }
        if (sscanf(ptr, "\"%[^\"]\" : \"%[^\"]\"", key, value) == 2) {
            addJSONValue(obj, trimWhitespace(key), trimWhitespace(value));
        }
        ptr += strlen(key) + strlen(value) + 6; // 6 for the characters " : " and quotes
    }
}

void printJSONObject(const JSONObject *obj) {
    printf("{\n");
    JSONValue *current = obj->head;
    while (current != NULL) {
        printf("\t\"%s\": \"%s\",\n", current->key, current->value);
        current = current->next;
    }
    printf("}\n");
}

int main() {
    const char *jsonStr = "{\"name\" : \"John\", \"age\" : \"30\", \"city\" : \"New York\"}";
    JSONObject obj;
    initJSONObject(&obj);
    
    parseJSON(jsonStr, &obj);
    
    printJSONObject(&obj);
    
    freeJSONObject(&obj);
    
    return 0;
}