//GPT-4o-mini DATASET v1.0 Category: Building a JSON Parser ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_JSON_LENGTH 2048
#define MAX_KEY_LENGTH 256
#define MAX_VALUE_LENGTH 256
#define MAX_PAIRS 128

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} KeyValuePair;

typedef struct {
    KeyValuePair pairs[MAX_PAIRS];
    size_t size;
} JSONObject;

void trim_whitespace(char **str) {
    char *end;
    while (isspace(**str)) (*str)++;
    end = *str + strlen(*str) - 1;
    while (end > *str && isspace(*end)) end--;
    *(end + 1) = '\0';
}

int parse_value(char **str, char *value) {
    trim_whitespace(str);
    if (**str == '"') {  // String value
        (*str)++;
        char *start = *str;
        while (**str && **str != '"') (*str)++;
        if (**str == '"') {
            size_t len = *str - start;
            if (len >= MAX_VALUE_LENGTH) return -1;  // Value too long
            strncpy(value, start, len);
            value[len] = '\0';
            (*str)++;
            return 0;
        }
    } else if (isdigit(**str) || **str == '-') {  // Number value
        char *start = *str;
        while (isdigit(**str) || **str == '-') (*str)++;
        size_t len = *str - start;
        if (len >= MAX_VALUE_LENGTH) return -1;  // Value too long
        strncpy(value, start, len);
        value[len] = '\0';
        return 0;
    }
    return -1;  // Invalid value
}

int parse_key_value(char **str, KeyValuePair *pair) {
    trim_whitespace(str);
    if (**str == '"') {  // Key
        (*str)++;
        char *start = *str;
        while (**str && **str != '"') (*str)++;
        if (**str == '"') {
            size_t len = *str - start;
            if (len >= MAX_KEY_LENGTH) return -1;  // Key too long
            strncpy(pair->key, start, len);
            pair->key[len] = '\0';
            (*str)++;
            trim_whitespace(str);
            if (**str == ':') {
                (*str)++;
                if (parse_value(str, pair->value) == 0) {
                    return 0;
                }
            }
        }
    }
    return -1;  // Invalid key-value pair
}

int parse_json(const char *json_str, JSONObject *json_obj) {
    char *str = (char *)json_str;
    json_obj->size = 0;

    if (*str != '{') return -1;  // Must start with '{'
    str++;  // Skip '{'

    while (*str) {
        if (json_obj->size >= MAX_PAIRS) return -1;  // Exceeded max pairs
        if (parse_key_value(&str, &json_obj->pairs[json_obj->size]) == -1) return -1;

        json_obj->size++;
        trim_whitespace(&str);
        if (*str == '}') break;  // End of object
        if (*str == ',') str++;  // Skip comma
    }

    return (*str == '}') ? 0 : -1;  // Must end with '}'
}

void print_json_object(const JSONObject *json_obj) {
    printf("{\n");
    for (size_t i = 0; i < json_obj->size; i++) {
        printf("  \"%s\": \"%s\"", json_obj->pairs[i].key, json_obj->pairs[i].value);
        if (i < json_obj->size - 1) printf(",");
        printf("\n");
    }
    printf("}\n");
}

int main() {
    const char *json_str = "{\"name\": \"John Doe\", \"age\": \"30\", \"city\": \"New York\"}";
    JSONObject json_obj;

    if (parse_json(json_str, &json_obj) == 0) {
        print_json_object(&json_obj);
    } else {
        printf("Failed to parse JSON.\n");
    }

    return 0;
}