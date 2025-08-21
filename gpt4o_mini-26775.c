//GPT-4o-mini DATASET v1.0 Category: Building a JSON Parser ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct JsonValue {
    enum { JSON_NULL, JSON_BOOLEAN, JSON_NUMBER, JSON_STRING, JSON_OBJECT, JSON_ARRAY } type;
    union {
        int boolean; // 1 for true, 0 for false
        double number;
        char *string;
        struct JsonValue **array; // Dynamic array of JsonValues
        struct {
            char **keys; // Keys for the object
            struct JsonValue **values; // Values for each key
            size_t size; // Number of keys/values
        } object;
    } data;
} JsonValue;

void parse_json(const char *json, size_t *index, JsonValue *value);
void skip_whitespace(const char *json, size_t *index);
void parse_string(const char *json, size_t *index, JsonValue *value);
void parse_number(const char *json, size_t *index, JsonValue *value);
void parse_array(const char *json, size_t *index, JsonValue *value);
void parse_object(const char *json, size_t *index, JsonValue *value);
void print_json(JsonValue value, int indent);
void free_json(JsonValue value);

int main() {
    const char *json_input = "{\"name\":\"John\", \"age\":30, \"is_student\":false, \"courses\":[\"Math\",\"Science\"]}";
    size_t index = 0;

    JsonValue json_value;
    parse_json(json_input, &index, &json_value);
    print_json(json_value, 0);
    free_json(json_value);
    
    return 0;
}

void skip_whitespace(const char *json, size_t *index) {
    while (isspace(json[*index])) {
        (*index)++;
    }
}

void parse_json(const char *json, size_t *index, JsonValue *value) {
    skip_whitespace(json, index);
    
    if (json[*index] == '{') {
        value->type = JSON_OBJECT;
        parse_object(json, index, value);
    } else if (json[*index] == '[') {
        value->type = JSON_ARRAY;
        parse_array(json, index, value);
    } else if (json[*index] == '"') {
        value->type = JSON_STRING;
        parse_string(json, index, value);
    } else if (isdigit(json[*index]) || json[*index] == '-') {
        value->type = JSON_NUMBER;
        parse_number(json, index, value);
    } else if (strncmp(json + *index, "true", 4) == 0) {
        value->type = JSON_BOOLEAN;
        value->data.boolean = 1;
        *index += 4;
    } else if (strncmp(json + *index, "false", 5) == 0) {
        value->type = JSON_BOOLEAN;
        value->data.boolean = 0;
        *index += 5;
    } else if (strncmp(json + *index, "null", 4) == 0) {
        value->type = JSON_NULL;
        *index += 4;
    }
}

void parse_string(const char *json, size_t *index, JsonValue *value) {
    (*index)++; // Skip the opening quote
    size_t start = *index;
    
    while (json[*index] != '"') {
        if (json[*index] == '\\') (*index)++; // Skip escape character
        (*index)++;
    }
    
    size_t length = *index - start;
    value->data.string = malloc(length + 1);
    strncpy(value->data.string, json + start, length);
    value->data.string[length] = '\0';
    
    (*index)++; // Skip the closing quote
}

void parse_number(const char *json, size_t *index, JsonValue *value) {
    char *end_ptr;
    value->data.number = strtod(json + *index, &end_ptr);
    *index = end_ptr - json; // Update index to the end of number
}

void parse_array(const char *json, size_t *index, JsonValue *value) {
    (*index)++; // Skip '['
    value->data.array = malloc(sizeof(JsonValue *) * 10); // Initial size
    value->data.array[0] = NULL; // Start with empty
    size_t array_size = 0;

    while (1) {
        skip_whitespace(json, index);
        if (json[*index] == ']') {
            (*index)++;
            break;
        }

        value->data.array[array_size] = malloc(sizeof(JsonValue));
        parse_json(json, index, value->data.array[array_size]);
        array_size++;

        skip_whitespace(json, index);
        if (json[*index] == ',') {
            (*index)++;
            continue;
        } else if (json[*index] == ']') {
            (*index)++;
            break;
        }
    }
    value->data.array[array_size] = NULL; // Mark end of array
}

void parse_object(const char *json, size_t *index, JsonValue *value) {
    (*index)++; // Skip '{'
    value->data.object.keys = malloc(sizeof(char *) * 10);
    value->data.object.values = malloc(sizeof(JsonValue *) * 10);
    value->data.object.size = 0;

    while (1) {
        skip_whitespace(json, index);
        if (json[*index] == '}') {
            (*index)++;
            break;
        }

        JsonValue key;
        parse_string(json, index, &key);
        value->data.object.keys[value->data.object.size] = key.data.string;

        skip_whitespace(json, index);
        if (json[*index] != ':') return; // Error: expected ':' 
        (*index)++; // Skip ':'

        value->data.object.values[value->data.object.size] = malloc(sizeof(JsonValue));
        parse_json(json, index, value->data.object.values[value->data.object.size]);
        value->data.object.size++;

        skip_whitespace(json, index);
        if (json[*index] == ',') {
            (*index)++;
            continue;
        } else if (json[*index] == '}') {
            (*index)++;
            break;
        }
    }
}

void print_json(JsonValue value, int indent) {
    for (int i = 0; i < indent; i++) putchar(' ');

    switch (value.type) {
        case JSON_OBJECT: {
            printf("{\n");
            for (size_t i = 0; i < value.data.object.size; i++) {
                printf("%*s\"%s\": ", indent + 2, "", value.data.object.keys[i]);
                print_json(*value.data.object.values[i], indent + 2);
                if (i < value.data.object.size - 1) printf(",\n");
            }
            printf("\n%*s}", indent, "");
            break;
        }
        case JSON_ARRAY: {
            printf("[\n");
            for (size_t i = 0; value.data.array[i] != NULL; i++) {
                printf("%*s", indent + 2, "");
                print_json(*value.data.array[i], indent + 2);
                if (value.data.array[i + 1] != NULL) printf(",\n");
            }
            printf("\n%*s]", indent, "");
            break;
        }
        case JSON_STRING:
            printf("\"%s\"", value.data.string);
            break;
        case JSON_NUMBER:
            printf("%lf", value.data.number);
            break;
        case JSON_BOOLEAN:
            printf(value.data.boolean ? "true" : "false");
            break;
        case JSON_NULL:
            printf("null");
            break;
    }
}

void free_json(JsonValue value) {
    switch (value.type) {
        case JSON_STRING:
            free(value.data.string);
            break;
        case JSON_ARRAY:
            for (size_t i = 0; value.data.array[i] != NULL; i++) {
                free_json(*value.data.array[i]);
                free(value.data.array[i]);
            }
            free(value.data.array);
            break;
        case JSON_OBJECT:
            for (size_t i = 0; i < value.data.object.size; i++) {
                free(value.data.object.keys[i]);
                free_json(*value.data.object.values[i]);
                free(value.data.object.values[i]);
            }
            free(value.data.object.keys);
            free(value.data.object.values);
            break;
        default:
            break;
    }
}