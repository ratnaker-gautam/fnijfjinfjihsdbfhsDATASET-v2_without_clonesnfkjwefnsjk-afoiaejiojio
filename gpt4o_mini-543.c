//GPT-4o-mini DATASET v1.0 Category: Building a JSON Parser ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_BUFFER_SIZE 1024
#define MAX_JSON_OBJECT_SIZE 512

typedef enum {
    JSON_NULL,
    JSON_TRUE,
    JSON_FALSE,
    JSON_NUMBER,
    JSON_STRING,
    JSON_ARRAY,
    JSON_OBJECT
} JsonType;

typedef struct JsonValue {
    JsonType type;
    union {
        double number;
        char *string;
        struct JsonValue *array;
        struct {
            char *key;
            struct JsonValue *value;
        } *object;
    };
    size_t length; // For array or object
} JsonValue;

// Function declarations
JsonValue* parse_json(const char *json);
void free_json(JsonValue *value);
void print_json(JsonValue *value, int indent);
void skip_whitespace(const char **json);
JsonValue* parse_value(const char **json);
JsonValue* parse_object(const char **json);
JsonValue* parse_array(const char **json);
JsonValue* parse_string(const char **json);
JsonValue* parse_number(const char **json);
void expect(const char **json, char expected);
void handle_error(const char *message);

int main() {
    char json_input[MAX_BUFFER_SIZE];

    printf("Enter JSON input: ");
    if (fgets(json_input, sizeof(json_input), stdin) == NULL) {
        handle_error("Failed to read input.");
    }

    JsonValue *parsed_json = parse_json(json_input);
    if (parsed_json) {
        printf("Parsed JSON:\n");
        print_json(parsed_json, 0);
        free_json(parsed_json);
    }

    return 0;
}

void handle_error(const char *message) {
    fprintf(stderr, "Error: %s\n", message);
    exit(EXIT_FAILURE);
}

void skip_whitespace(const char **json) {
    while (isspace(**json)) {
        (*json)++;
    }
}

JsonValue* parse_json(const char *json) {
    skip_whitespace(&json);
    JsonValue *value = parse_value(&json);
    skip_whitespace(&json);
    if (*json != '\0') {
        handle_error("Additional data after JSON value.");
    }
    return value;
}

JsonValue* parse_value(const char **json) {
    skip_whitespace(json);
    if (**json == '{') {
        return parse_object(json);
    } else if (**json == '[') {
        return parse_array(json);
    } else if (**json == '"') {
        return parse_string(json);
    } else if (isdigit(**json) || **json == '-') {
        return parse_number(json);
    } else if (strncmp(*json, "true", 4) == 0) {
        *json += 4;
        JsonValue *value = malloc(sizeof(JsonValue));
        value->type = JSON_TRUE;
        return value;
    } else if (strncmp(*json, "false", 5) == 0) {
        *json += 5;
        JsonValue *value = malloc(sizeof(JsonValue));
        value->type = JSON_FALSE;
        return value;
    } else if (strncmp(*json, "null", 4) == 0) {
        *json += 4;
        JsonValue *value = malloc(sizeof(JsonValue));
        value->type = JSON_NULL;
        return value;
    }
    handle_error("Unexpected character while parsing.");
    return NULL; // To placate the compiler
}

JsonValue* parse_object(const char **json) {
    JsonValue *object = malloc(sizeof(JsonValue));
    object->type = JSON_OBJECT;
    object->length = 0;
    object->object = malloc(MAX_JSON_OBJECT_SIZE * sizeof(*(object->object)));

    expect(json, '{');
    skip_whitespace(json);

    while (**json != '}') {
        JsonValue *key = parse_string(json);
        skip_whitespace(json);
        expect(json, ':');
        skip_whitespace(json);
        JsonValue *value = parse_value(json);
        object->object[object->length].key = key->string;
        object->object[object->length].value = value;
        object->length++;

        skip_whitespace(json);
        if (**json == ',') {
            (*json)++;
        } else {
            break;
        }
        skip_whitespace(json);
    }

    expect(json, '}');
    return object;
}

JsonValue* parse_array(const char **json) {
    JsonValue *array = malloc(sizeof(JsonValue));
    array->type = JSON_ARRAY;
    array->length = 0;
    array->array = malloc(MAX_JSON_OBJECT_SIZE * sizeof(*(array->array)));

    expect(json, '[');
    skip_whitespace(json);

    while (**json != ']') {
        JsonValue *value = parse_value(json);
        array->array[array->length++] = *value; // Assume no nested arrays for simplicity

        skip_whitespace(json);
        if (**json == ',') {
            (*json)++;
        } else {
            break;
        }
        skip_whitespace(json);
    }

    expect(json, ']');
    return array;
}

JsonValue* parse_string(const char **json) {
    expect(json, '"');
    const char *start = *json;
    while (**json != '"') {
        if (**json == '\\') {
            (*json)++; // Skip escape character
        }
        (*json)++;
    }
    size_t length = *json - start;
    char *str = malloc(length + 1);
    strncpy(str, start, length);
    str[length] = '\0';
    (*json)++; // Skip the closing '"'

    JsonValue *value = malloc(sizeof(JsonValue));
    value->type = JSON_STRING;
    value->string = str;
    return value;
}

JsonValue* parse_number(const char **json) {
    char *end;
    double number = strtod(*json, &end);
    if (end == *json) {
        handle_error("Invalid number.");
    }
    *json = end;

    JsonValue *value = malloc(sizeof(JsonValue));
    value->type = JSON_NUMBER;
    value->number = number;
    return value;
}

void expect(const char **json, char expected) {
    if (**json != expected) {
        handle_error("Unexpected character!");
    }
    (*json)++;
}

void free_json(JsonValue *value) {
    if (value == NULL) return;
    switch (value->type) {
        case JSON_STRING:
            free(value->string);
            break;
        case JSON_ARRAY:
            for (size_t i = 0; i < value->length; i++) {
                free_json(&value->array[i]);
            }
            free(value->array);
            break;
        case JSON_OBJECT:
            for (size_t i = 0; i < value->length; i++) {
                free(value->object[i].key);
                free_json(value->object[i].value);
            }
            free(value->object);
            break;
        default:
            break;
    }
    free(value);
}

void print_json(JsonValue *value, int indent) {
    if (value == NULL) return;

    for (int i = 0; i < indent; i++) {
        printf("  ");
    }

    switch (value->type) {
        case JSON_NUMBER:
            printf("%f\n", value->number);
            break;
        case JSON_STRING:
            printf("\"%s\"\n", value->string);
            break;
        case JSON_ARRAY:
            printf("[\n");
            for (size_t i = 0; i < value->length; i++) {
                print_json(&value->array[i], indent + 1);
            }
            for (int i = 0; i < indent; i++) {
                printf("  ");
            }
            printf("]\n");
            break;
        case JSON_OBJECT:
            printf("{\n");
            for (size_t i = 0; i < value->length; i++) {
                print_json(value->object[i].value, indent + 1);
            }
            for (int i = 0; i < indent; i++) {
                printf("  ");
            }
            printf("}\n");
            break;
        case JSON_TRUE:
            printf("true\n");
            break;
        case JSON_FALSE:
            printf("false\n");
            break;
        case JSON_NULL:
            printf("null\n");
            break;
    }
}