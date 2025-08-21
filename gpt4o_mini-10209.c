//GPT-4o-mini DATASET v1.0 Category: Building a JSON Parser ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LEN 1024

typedef struct JSONValue {
    enum { JSON_NULL, JSON_TRUE, JSON_FALSE, JSON_NUMBER, JSON_STRING, JSON_OBJECT, JSON_ARRAY } type;
    union {
        double number;  // For numbers
        char *string;   // For strings
        struct JSONValue *array; // For arrays
        struct {
            char **keys; // For object keys
            struct JSONValue *values; // For object values
        } object;
    } value;
} JSONValue;

void trim_whitespace(char **str) {
    while (isspace(**str)) (*str)++;
    char *end = *str + strlen(*str) - 1;
    while (end > *str && isspace(*end)) end--;
    *(end + 1) = '\0';
}

JSONValue *parse_value(char **str);
JSONValue *parse_object(char **str);
JSONValue *parse_array(char **str);
JSONValue *parse_string(char **str);
JSONValue *parse_number(char **str);
int parse_literal(char **str, const char *literal, JSONValue *value);
void free_json_value(JSONValue *value);
void print_json_value(JSONValue *value, int indent);

JSONValue *parse(const char *json) {
    char *p = (char *)json;
    return parse_value(&p);
}

JSONValue *parse_value(char **str) {
    trim_whitespace(str);
    if (**str == '{') return parse_object(str);
    else if (**str == '[') return parse_array(str);
    else if (**str == '\"') return parse_string(str);
    else if (isdigit(**str) || **str == '-') return parse_number(str);
    else if (strncmp(*str, "true", 4) == 0) {
        *str += 4;
        JSONValue *value = malloc(sizeof(JSONValue));
        value->type = JSON_TRUE;
        return value;
    } else if (strncmp(*str, "false", 5) == 0) {
        *str += 5;
        JSONValue *value = malloc(sizeof(JSONValue));
        value->type = JSON_FALSE;
        return value;
    } else if (strncmp(*str, "null", 4) == 0) {
        *str += 4;
        JSONValue *value = malloc(sizeof(JSONValue));
        value->type = JSON_NULL;
        return value;
    }
    return NULL; // Error handling
}

JSONValue *parse_object(char **str) {
    JSONValue *value = malloc(sizeof(JSONValue));
    value->type = JSON_OBJECT;
    value->value.object.keys = malloc(MAX_LEN * sizeof(char *));
    value->value.object.values = malloc(MAX_LEN * sizeof(JSONValue));
    int index = 0;

    (*str)++; // Skip '{'
    trim_whitespace(str);
    
    while (**str != '}') {
        if (index >= MAX_LEN) {
            fprintf(stderr, "Error: Maximum object size exceeded.\n");
            exit(EXIT_FAILURE);
        }
        if (**str == '\"') {
            value->value.object.keys[index] = parse_string(str)->value.string;
        }
        trim_whitespace(str);
        if (**str != ':') {
            fprintf(stderr, "Expected ':', found '%c'\n", **str);
            exit(EXIT_FAILURE);
        }
        (*str)++; // Skip ':'
        trim_whitespace(str);
        value->value.object.values[index] = *parse_value(str);
        index++;
        
        trim_whitespace(str);
        if (**str == ',') (*str)++; // Skip ','
        trim_whitespace(str);
    }
    (*str)++; // Skip '}'
    return value;
}

JSONValue *parse_array(char **str) {
    JSONValue *value = malloc(sizeof(JSONValue));
    value->type = JSON_ARRAY;
    value->value.array = malloc(MAX_LEN * sizeof(JSONValue));
    int index = 0;

    (*str)++; // Skip '['
    trim_whitespace(str);
    
    while (**str != ']') {
        if (index >= MAX_LEN) {
            fprintf(stderr, "Error: Maximum array size exceeded.\n");
            exit(EXIT_FAILURE);
        }
        value->value.array[index] = *parse_value(str);
        index++;
        
        trim_whitespace(str);
        if (**str == ',') (*str)++; // Skip ','
        trim_whitespace(str);
    }
    (*str)++; // Skip ']'
    return value;
}

JSONValue *parse_string(char **str) {
    JSONValue *value = malloc(sizeof(JSONValue));
    value->type = JSON_STRING;
    (*str)++; // Skip '\"'
    
    char *start = *str;
    while (**str != '\"' && **str != '\0') {
        (*str)++;
    }
    int length = *str - start;
    value->value.string = malloc(length + 1);
    strncpy(value->value.string, start, length);
    value->value.string[length] = '\0';
    
    (*str)++; // Skip '\"'
    return value;
}

JSONValue *parse_number(char **str) {
    JSONValue *value = malloc(sizeof(JSONValue));
    value->type = JSON_NUMBER;

    char *end;
    value->value.number = strtod(*str, &end);
    *str = end; // Move the pointer to the end of number
    return value;
}

void free_json_value(JSONValue *value) {
    if (!value) return;
    switch (value->type) {
        case JSON_STRING:
            free(value->value.string);
            break;
        case JSON_OBJECT:
            free(value->value.object.keys);
            free(value->value.object.values);
            break;
        case JSON_ARRAY:
            // Handle freeing array elements
            break;
        default:
            break;
    }
    free(value);
}

void print_json_value(JSONValue *value, int indent) {
    if (!value) return;

    for (int i = 0; i < indent; ++i) printf(" ");
    
    switch (value->type) {
        case JSON_NULL:
            printf("null");
            break;
        case JSON_TRUE:
            printf("true");
            break;
        case JSON_FALSE:
            printf("false");
            break;
        case JSON_NUMBER:
            printf("%lf", value->value.number);
            break;
        case JSON_STRING:
            printf("\"%s\"", value->value.string);
            break;
        case JSON_OBJECT:
            printf("{\n");
            for (int i = 0; i < MAX_LEN; i++) {
                if (value->value.object.keys[i] != NULL) {
                    print_json_value(&value->value.object.values[i], indent + 2);
                }
            }
            for (int i = 0; i < indent; ++i) printf(" ");
            printf("}");
            break;
        case JSON_ARRAY:
            printf("[\n");
            /* Print array elements (similar to objects) */
            for (int i = 0; i < MAX_LEN; i++) {
                if (1) { // Replace with actual logic to save array elements
                    print_json_value(&value->value.array[i], indent + 2);
                }
            }
            for (int i = 0; i < indent; ++i) printf(" ");
            printf("]");
            break;
    }
    printf("\n");
}

int main() {
    const char *json_input = "{\"name\":\"John\", \"age\":30, \"is_student\":false, \"languages\":[\"English\", \"Spanish\"]}";
    JSONValue *parsed_json = parse(json_input);
    print_json_value(parsed_json, 0);
    free_json_value(parsed_json);
    return 0;
}