//GPT-4o-mini DATASET v1.0 Category: Building a JSON Parser ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>

#define MAX_JSON_LENGTH 4096

typedef enum {
    JSON_TYPE_NULL,
    JSON_TYPE_BOOLEAN,
    JSON_TYPE_NUMBER,
    JSON_TYPE_STRING,
    JSON_TYPE_OBJECT,
    JSON_TYPE_ARRAY
} JsonType;

typedef struct JsonValue {
    JsonType type;
    union {
        bool boolean;
        double number;
        char *string;
        struct JsonValue *array; // pointers to JsonValue for arrays
        struct {
            char **keys;
            struct JsonValue *values;
        } object; // keys and values for objects
    } value;
    int count; // size for array or object
} JsonValue;

void free_json_value(JsonValue *value) {
    if (value) {
        if (value->type == JSON_TYPE_STRING) {
            free(value->value.string);
        } else if (value->type == JSON_TYPE_OBJECT) {
            for (int i = 0; i < value->count; i++) {
                free(value->value.object.keys[i]);
                free_json_value(&value->value.object.values[i]);
            }
            free(value->value.object.keys);
            free(value->value.object.values);
        } else if (value->type == JSON_TYPE_ARRAY) {
            for (int i = 0; i < value->count; i++) {
                free_json_value(&value->value.array[i]);
            }
            free(value->value.array);
        }
        free(value);
    }
}

int skip_whitespace(const char **json) {
    while (isspace(**json)) (*json)++;
    return 0;
}

bool parse_boolean(const char **json, JsonValue *value) {
    if (strncmp(*json, "true", 4) == 0) {
        value->type = JSON_TYPE_BOOLEAN;
        value->value.boolean = true;
        *json += 4;
        return true;
    } else if (strncmp(*json, "false", 5) == 0) {
        value->type = JSON_TYPE_BOOLEAN;
        value->value.boolean = false;
        *json += 5;
        return true;
    }
    return false;
}

bool parse_number(const char **json, JsonValue *value) {
    char *end;
    value->value.number = strtod(*json, &end);
    if (end == *json) return false; // no conversion was done
    value->type = JSON_TYPE_NUMBER;
    *json = end;
    return true;
}

bool parse_string(const char **json, JsonValue *value) {
    if (**json != '"') return false;
    (*json)++; // skip opening quote
    const char *start = *json;
    while (**json && **json != '"') {
        if (**json == '\\') (*json)++; // escape character
        (*json)++;
    }
    if (**json != '"') return false; // must end with closing quote
    value->type = JSON_TYPE_STRING;
    value->count = (*json - start);
    value->value.string = malloc(value->count + 1);
    strncpy(value->value.string, start, value->count);
    value->value.string[value->count] = '\0'; // null-terminate string
    (*json)++; // skip closing quote
    return true;
}

bool parse_value(const char **json, JsonValue *value);

bool parse_array(const char **json, JsonValue *value) {
    if (**json != '[') return false;
    (*json)++; // skip opening bracket
    skip_whitespace(json);

    value->type = JSON_TYPE_ARRAY;
    value->count = 0;
    value->value.array = malloc(sizeof(JsonValue) * MAX_JSON_LENGTH); // max length
    while (**json != ']') {
        if (value->count >= MAX_JSON_LENGTH) return false; // prevent overflow
        if (!parse_value(json, &value->value.array[value->count])) return false;
        value->count++;
        skip_whitespace(json);
        if (**json == ',') {
            (*json)++; // skip comma
            skip_whitespace(json);
        } else if (**json != ']') {
            return false; // expected comma or closing bracket
        }
    }
    (*json)++; // skip closing bracket
    return true;
}

bool parse_object(const char **json, JsonValue *value) {
    if (**json != '{') return false;
    (*json)++; // skip opening brace
    skip_whitespace(json);

    value->type = JSON_TYPE_OBJECT;
    value->count = 0;
    value->value.object.keys = malloc(sizeof(char *) * MAX_JSON_LENGTH);
    value->value.object.values = malloc(sizeof(JsonValue) * MAX_JSON_LENGTH);

    while (**json != '}') {
        if (value->count >= MAX_JSON_LENGTH) return false; // prevent overflow
        if (!parse_string(json, &value->value.object.values[value->count])) return false;
        value->value.object.keys[value->count] = value->value.object.values[value->count].value.string;
        skip_whitespace(json);
        if (**json != ':') return false; // expect colon
        (*json)++; // skip colon
        skip_whitespace(json);
        if (!parse_value(json, &value->value.object.values[value->count])) return false;
        value->count++;
        skip_whitespace(json);
        if (**json == ',') {
            (*json)++; // skip comma
            skip_whitespace(json);
        } else if (**json != '}') {
            return false; // expected comma or closing brace
        }
    }
    (*json)++; // skip closing brace
    return true;
}

bool parse_value(const char **json, JsonValue *value) {
    skip_whitespace(json);
    if (**json == 'n') {
        value->type = JSON_TYPE_NULL;
        (*json) += 4; // "null"
        return true;
    } else if (**json == 't' || **json == 'f') {
        return parse_boolean(json, value);
    } else if (isdigit(**json) || **json == '-') {
        return parse_number(json, value);
    } else if (**json == '"') {
        return parse_string(json, value);
    } else if (**json == '[') {
        return parse_array(json, value);
    } else if (**json == '{') {
        return parse_object(json, value);
    }
    return false;
}

bool parse_json(const char *json_string, JsonValue *value) {
    const char *json = json_string;
    return parse_value(&json, value) && *json == '\0';
}

void print_json_value(JsonValue *value, int depth) {
    for (int i = 0; i < depth; i++) printf("  ");
    switch (value->type) {
        case JSON_TYPE_NULL:
            printf("null\n");
            break;
        case JSON_TYPE_BOOLEAN:
            printf(value->value.boolean ? "true\n" : "false\n");
            break;
        case JSON_TYPE_NUMBER:
            printf("%f\n", value->value.number);
            break;
        case JSON_TYPE_STRING:
            printf("\"%s\"\n", value->value.string);
            break;
        case JSON_TYPE_ARRAY:
            printf("[\n");
            for (int i = 0; i < value->count; i++) {
                print_json_value(&value->value.array[i], depth + 1);
            }
            for (int i = 0; i < depth; i++) printf("  ");
            printf("]\n");
            break;
        case JSON_TYPE_OBJECT:
            printf("{\n");
            for (int i = 0; i < value->count; i++) {
                for (int j = 0; j < depth + 1; j++) printf("  ");
                printf("\"%s\": ", value->value.object.keys[i]);
                print_json_value(&value->value.object.values[i], depth + 1);
            }
            for (int i = 0; i < depth; i++) printf("  ");
            printf("}\n");
            break;
    }
}

int main() {
    const char *json_string = "{\"name\":\"John\", \"age\":30, \"is_student\":false, \"scores\":[85, 90, 78]}";
    JsonValue root;

    if (parse_json(json_string, &root)) {
        printf("Parsed JSON:\n");
        print_json_value(&root, 0);
        free_json_value(&root);
    } else {
        printf("Failed to parse JSON!\n");
    }

    return 0;
}