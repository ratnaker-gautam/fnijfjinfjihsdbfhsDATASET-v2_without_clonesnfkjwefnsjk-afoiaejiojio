//GPT-4o-mini DATASET v1.0 Category: Building a JSON Parser ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct JsonValue {
    enum { JSON_NULL, JSON_BOOL, JSON_NUMBER, JSON_STRING, JSON_ARRAY, JSON_OBJECT } type;
    union {
        int boolean;
        double number;
        char *string;
        struct JsonValue **array; // Dynamic array of JsonValue
        struct KeyValuePair *object; // Dynamic object of key-value pairs
    } value;
    struct JsonValue *next; // For linked list (array or object)
} JsonValue;

typedef struct KeyValuePair {
    char *key;
    JsonValue *value;
    struct KeyValuePair *next;
} KeyValuePair;

JsonValue* parseJson(const char *json);
JsonValue* parseValue(const char **json);
void skipWhitespace(const char **json);
JsonValue* parseString(const char **json);
JsonValue* parseNumber(const char **json);
JsonValue* parseArray(const char **json);
JsonValue* parseObject(const char **json);
void freeJson(JsonValue *value);
void printJson(JsonValue *value, int indent);

int main() {
    const char *jsonStr = "{ \"name\": \"John\", \"age\": 30, \"is_member\": true, \"friends\": [\"Alice\", \"Bob\"] }";
    JsonValue *jsonValue = parseJson(jsonStr);
    if (jsonValue != NULL) {
        printJson(jsonValue, 0);
        freeJson(jsonValue);
    } else {
        printf("Failed to parse JSON.\n");
    }
    return 0;
}

JsonValue* parseJson(const char *json) {
    const char *current = json;
    skipWhitespace(&current);
    JsonValue *value = parseValue(&current);
    if (*current != '\0') {
        freeJson(value);
        return NULL; // Invalid JSON
    }
    return value;
}

JsonValue* parseValue(const char **json) {
    if (**json == '{') return parseObject(json);
    if (**json == '[') return parseArray(json);
    if (**json == '"') return parseString(json);
    if (isdigit(**json) || **json == '-') return parseNumber(json);
    if (strncmp(*json, "true", 4) == 0) {
        *json += 4;
        JsonValue *v = malloc(sizeof(JsonValue));
        v->type = JSON_BOOL;
        v->value.boolean = 1;
        return v;
    }
    if (strncmp(*json, "false", 5) == 0) {
        *json += 5;
        JsonValue *v = malloc(sizeof(JsonValue));
        v->type = JSON_BOOL;
        v->value.boolean = 0;
        return v;
    }
    if (strncmp(*json, "null", 4) == 0) {
        *json += 4;
        JsonValue *v = malloc(sizeof(JsonValue));
        v->type = JSON_NULL;
        return v;
    }
    return NULL; // Invalid value
}

void skipWhitespace(const char **json) {
    while (isspace(**json)) (*json)++;
}

JsonValue* parseString(const char **json) {
    (*json)++; // Skip opening quote
    const char *start = *json;
    while (**json != '"') {
        if (**json == '\0') return NULL; // Unexpected end of string
        (*json)++;
    }
    size_t length = *json - start;
    JsonValue *value = malloc(sizeof(JsonValue));
    value->type = JSON_STRING;
    value->value.string = malloc(length + 1);
    strncpy(value->value.string, start, length);
    value->value.string[length] = '\0';
    (*json)++; // Skip closing quote
    return value;
}

JsonValue* parseNumber(const char **json) {
    const char *start = *json;
    if (**json == '-') (*json)++;
    while (isdigit(**json)) (*json)++;
    if (**json == '.') {
        (*json)++;
        while (isdigit(**json)) (*json)++;
    }
    JsonValue *value = malloc(sizeof(JsonValue));
    value->type = JSON_NUMBER;
    char *end;
    value->value.number = strtod(start, &end);
    if (end == start) {
        free(value);
        return NULL; // Not a valid number
    }
    return value;
}

JsonValue* parseArray(const char **json) {
    (*json)++; // Skip opening bracket
    JsonValue *array = NULL;
    JsonValue **current = &array;

    while (1) {
        skipWhitespace(json);
        if (**json == ']') {
            (*json)++; // Skip closing bracket
            break;
        }
        JsonValue *value = parseValue(json);
        if (!value) {
            freeJson(array);
            return NULL; // Error while parsing array
        }
        *current = value;
        current = &value->next; // Move to the next element
        skipWhitespace(json);
        if (**json == ']') {
            (*json)++; // Skip closing bracket
            break;
        }
        if (**json != ',') {
            freeJson(array);
            return NULL; // Invalid array
        }
        (*json)++;
    }
    return array;
}

JsonValue* parseObject(const char **json) {
    (*json)++; // Skip opening brace
    KeyValuePair *object = NULL;
    KeyValuePair **current = &object;

    while (1) {
        skipWhitespace(json);
        if (**json == '}') {
            (*json)++; // Skip closing brace
            break;
        }
        JsonValue *keyValue = parseString(json);
        if (!keyValue) {
            freeJson((JsonValue *)object);
            return NULL; // Error while parsing object
        }

        skipWhitespace(json);
        if (**json != ':') {
            freeJson((JsonValue *)object);
            return NULL; // Invalid object
        }
        (*json)++; // Skip colon

        JsonValue *value = parseValue(json);
        if (!value) {
            free(keyValue->value.string);
            free(keyValue);
            freeJson((JsonValue *)object);
            return NULL; // Error while parsing value
        }

        KeyValuePair *pair = malloc(sizeof(KeyValuePair));
        pair->key = keyValue->value.string;
        pair->value = value;
        pair->next = NULL;
        *current = pair;
        current = &pair->next;

        free(keyValue); // Free the temporary key-value struct

        skipWhitespace(json);
        if (**json == '}') {
            (*json)++; // Skip closing brace
            break;
        }
        if (**json != ',') {
            freeJson((JsonValue *)object);
            return NULL; // Invalid object
        }
        (*json)++;
    }
    return (JsonValue *)object; // Return the parsed object
}

void freeJson(JsonValue *value) {
    if (!value) return;
    switch (value->type) {
        case JSON_STRING:
            free(value->value.string);
            break;
        case JSON_ARRAY:
            {
                JsonValue *elem = value->value.array;
                while (elem) {
                    JsonValue *next = elem->next;
                    freeJson(elem);
                    elem = next;
                }
                break;
            }
        case JSON_OBJECT:
            {
                KeyValuePair *pair = value->value.object;
                while (pair) {
                    KeyValuePair *next = pair->next;
                    free(pair->key);
                    freeJson(pair->value);
                    free(pair);
                    pair = next;
                }
                break;
            }
        default:
            break;
    }
    free(value);
}

void printJson(JsonValue *value, int indent) {
    if (!value) return;
    for (int i = 0; i < indent; i++) printf("  ");
    switch (value->type) {
        case JSON_NULL:
            printf("null\n");
            break;
        case JSON_BOOL:
            printf(value->value.boolean ? "true\n" : "false\n");
            break;
        case JSON_NUMBER:
            printf("%f\n", value->value.number);
            break;
        case JSON_STRING:
            printf("\"%s\"\n", value->value.string);
            break;
        case JSON_ARRAY:
            printf("[\n");
            {
                JsonValue *elem = value->value.array;
                while (elem) {
                    printJson(elem, indent + 1);
                    elem = elem->next;
                    if (elem) for (int i = 0; i < indent; i++) printf("  ");
                }
            }
            printf("]\n");
            break;
        case JSON_OBJECT:
            printf("{\n");
            {
                KeyValuePair *pair = value->value.object;
                while (pair) {
                    for (int i = 0; i < indent + 1; i++) printf("  ");
                    printf("\"%s\": ", pair->key);
                    printJson(pair->value, indent + 1);
                    pair = pair->next;
                }
            }
            printf("}\n");
            break;
    }
}