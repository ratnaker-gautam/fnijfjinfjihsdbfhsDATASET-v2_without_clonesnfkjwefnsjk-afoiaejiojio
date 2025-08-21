//GPT-4o-mini DATASET v1.0 Category: Building a JSON Parser ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct JsonValue {
    enum { JSON_NULL, JSON_BOOLEAN, JSON_NUMBER, JSON_STRING, JSON_ARRAY, JSON_OBJECT } type;
    union {
        int boolean;
        double number;
        char *string;
        struct JsonValue **array;
        struct JsonObject *object;
    } value;
} JsonValue;

typedef struct JsonObject {
    char **keys;
    JsonValue **values;
    size_t size;
    size_t capacity;
} JsonObject;

JsonObject *create_json_object(size_t capacity) {
    JsonObject *obj = malloc(sizeof(JsonObject));
    obj->capacity = capacity;
    obj->size = 0;
    obj->keys = malloc(sizeof(char*) * capacity);
    obj->values = malloc(sizeof(JsonValue*) * capacity);
    return obj;
}

void resize_json_object(JsonObject *obj) {
    obj->capacity *= 2;
    obj->keys = realloc(obj->keys, sizeof(char*) * obj->capacity);
    obj->values = realloc(obj->values, sizeof(JsonValue*) * obj->capacity);
}

void add_to_json_object(JsonObject *obj, const char *key, JsonValue *value) {
    if (obj->size >= obj->capacity) {
        resize_json_object(obj);
    }
    obj->keys[obj->size] = strdup(key);
    obj->values[obj->size] = value;
    obj->size++;
}

void free_json_value(JsonValue *value) {
    if (!value) return;
    if (value->type == JSON_STRING) {
        free(value->value.string);
    } else if (value->type == JSON_ARRAY) {
        for (size_t i = 0; value->value.array[i]; i++) {
            free_json_value(value->value.array[i]);
        }
        free(value->value.array);
    } else if (value->type == JSON_OBJECT) {
        JsonObject *obj = value->value.object;
        for (size_t i = 0; i < obj->size; i++) {
            free(obj->keys[i]);
            free_json_value(obj->values[i]);
        }
        free(obj->keys);
        free(obj->values);
        free(obj);
    }
    free(value);
}

void free_json_object(JsonObject *obj) {
    if (!obj) return;
    for (size_t i = 0; i < obj->size; i++) {
        free(obj->keys[i]);
        free_json_value(obj->values[i]);
    }
    free(obj->keys);
    free(obj->values);
    free(obj);
}

JsonValue *parse_json_value(const char **input);
JsonValue *parse_json_object(const char **input);
JsonValue *parse_json_array(const char **input);
JsonValue *parse_json_string(const char **input);
JsonValue *parse_json_number(const char **input);
JsonValue *parse_json_boolean(const char **input);

JsonValue *parse_json(const char *input) {
    const char *p = input;
    return parse_json_value(&p);
}

JsonValue *parse_json_value(const char **input) {
    while (isspace(**input)) (*input)++;
    if (**input == '{') {
        return parse_json_object(input);
    } else if (**input == '[') {
        return parse_json_array(input);
    } else if (**input == '"') {
        return parse_json_string(input);
    } else if (isdigit(**input) || **input == '-') {
        return parse_json_number(input);
    } else if (**input == 't' || **input == 'f') {
        return parse_json_boolean(input);
    } else if (**input == 'n') {
        (*input)++;
        if (strncmp(*input, "ull", 3) == 0) {
            (*input) += 3;
            JsonValue *value = malloc(sizeof(JsonValue));
            value->type = JSON_NULL;
            return value;
        }
    }
    return NULL;
}

JsonValue *parse_json_object(const char **input) {
    (*input)++; // skip '{'
    JsonObject *obj = create_json_object(4);
    while (1) {
        while (isspace(**input)) (*input)++;
        if (**input == '}') {
            (*input)++;
            break;
        }
        if (**input != '"') return NULL;

        char *key = parse_json_string(input)->value.string;
        while (isspace(**input)) (*input)++;
        if (**input != ':') return NULL;
        (*input)++;

        JsonValue *value = parse_json_value(input);
        add_to_json_object(obj, key, value);
        free(key);

        while (isspace(**input)) (*input)++;
        if (**input == ',') {
            (*input)++;
        } else if (**input == '}') {
            (*input)++;
            break;
        } else {
            return NULL;
        }
    }
    JsonValue *value = malloc(sizeof(JsonValue));
    value->type = JSON_OBJECT;
    value->value.object = obj;
    return value;
}

JsonValue *parse_json_array(const char **input) {
    (*input)++; // skip '['
    size_t capacity = 4;
    JsonValue **array = malloc(sizeof(JsonValue*) * capacity);
    size_t size = 0;
    while (1) {
        while (isspace(**input)) (*input)++;
        if (**input == ']') {
            (*input)++;
            break;
        }

        if (size >= capacity) {
            capacity *= 2;
            array = realloc(array, sizeof(JsonValue*) * capacity);
        }

        array[size++] = parse_json_value(input);
        
        while (isspace(**input)) (*input)++;
        if (**input == ',') {
            (*input)++;
        } else if (**input == ']') {
            (*input)++;
            break;
        } else {
            return NULL;
        }
    }
    JsonValue *value = malloc(sizeof(JsonValue));
    value->type = JSON_ARRAY;
    value->value.array = malloc((size + 1) * sizeof(JsonValue*));
    memcpy(value->value.array, array, size * sizeof(JsonValue*));
    value->value.array[size] = NULL; // Null-terminated array
    free(array);
    return value;
}

JsonValue *parse_json_string(const char **input) {
    (*input)++; // skip '"'
    const char *start = *input;
    while (**input && **input != '"') {
        if (**input == '\\') {
            (*input)++; // skip the escape character
        }
        (*input)++;
    }
    size_t length = *input - start;
    char *string = malloc(length + 1);
    strncpy(string, start, length);
    string[length] = '\0';
    (*input)++; // skip closing '"'

    JsonValue *value = malloc(sizeof(JsonValue));
    value->type = JSON_STRING;
    value->value.string = string;
    return value;
}

JsonValue *parse_json_number(const char **input) {
    const char *start = *input;
    while (isdigit(**input) || **input == '-' || **input == '.') {
        (*input)++;
    }
    char *numStr = strndup(start, *input - start);
    JsonValue *value = malloc(sizeof(JsonValue));
    value->type = JSON_NUMBER;
    value->value.number = atof(numStr);
    free(numStr);
    return value;
}

JsonValue *parse_json_boolean(const char **input) {
    JsonValue *value = malloc(sizeof(JsonValue));
    if (**input == 't') {
        *input += 4; // "true"
        value->type = JSON_BOOLEAN;
        value->value.boolean = 1; // boolean true
    } else {
        *input += 5; // "false"
        value->type = JSON_BOOLEAN;
        value->value.boolean = 0; // boolean false
    }
    return value;
}

void print_json_value(JsonValue *value, int indent) {
    if (!value) {
        printf("null");
        return;
    }
    switch (value->type) {
        case JSON_NULL:
            printf("null");
            break;
        case JSON_BOOLEAN:
            printf(value->value.boolean ? "true" : "false");
            break;
        case JSON_NUMBER:
            printf("%f", value->value.number);
            break;
        case JSON_STRING:
            printf("\"%s\"", value->value.string);
            break;
        case JSON_ARRAY:
            printf("[");
            for (size_t i = 0; value->value.array[i]; i++) {
                print_json_value(value->value.array[i], indent + 1);
                if (value->value.array[i + 1]) {
                    printf(", ");
                }
            }
            printf("]");
            break;
        case JSON_OBJECT:
            printf("{\n");
            for (size_t i = 0; i < value->value.object->size; i++) {
                printf("%*s\"%s\": ", indent + 2, "", value->value.object->keys[i]);
                print_json_value(value->value.object->values[i], indent + 1);
                if (i < value->value.object->size - 1) {
                    printf(",\n");
                }
            }
            printf("\n%*s}", indent, "");
            break;
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <json_string>\n", argv[0]);
        return EXIT_FAILURE;
    }

    JsonValue *json = parse_json(argv[1]);
    if (json) {
        print_json_value(json, 0);
        printf("\n");
        free_json_value(json);
    } else {
        fprintf(stderr, "Failed to parse JSON.\n");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}