//GPT-4o-mini DATASET v1.0 Category: Building a JSON Parser ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_JSON_SIZE 1024

typedef enum { J_OBJECT, J_ARRAY, J_STRING, J_NUMBER, J_BOOLEAN, J_NULL } JsonType;

typedef struct {
    JsonType type;
    char *str_value;
    double num_value;
    int bool_value;
} JsonValue;

typedef struct {
    char key[MAX_JSON_SIZE];
    JsonValue value;
} JsonPair;

typedef struct {
    JsonPair pairs[MAX_JSON_SIZE];
    int pair_count;
} JsonObject;

void skip_whitespace(const char **json) {
    while (isspace(**json)) (*json)++;
}

JsonValue parse_value(const char **json);

JsonValue parse_string(const char **json) {
    JsonValue value;
    value.type = J_STRING;
    const char *start = ++(*json); // Skip the opening quote
    while (**json && **json != '\"') {
        if (**json == '\\') (*json)++; // Skip escaped character
        (*json)++;
    }
    size_t length = *json - start;
    value.str_value = (char *)malloc(length + 1);
    strncpy(value.str_value, start, length);
    value.str_value[length] = '\0';
    if (**json == '\"') (*json)++; // Skip the closing quote
    return value;
}

JsonValue parse_number(const char **json) {
    JsonValue value;
    value.type = J_NUMBER;
    char *end;
    value.num_value = strtod(*json, &end);
    *json = end; // Move the pointer forward
    return value;
}

JsonValue parse_boolean(const char **json) {
    JsonValue value;
    if (strncmp(*json, "true", 4) == 0) {
        value.type = J_BOOLEAN;
        value.bool_value = 1;
        *json += 4; // Skip past "true"
    } else {
        value.type = J_BOOLEAN;
        value.bool_value = 0;
        *json += 5; // Skip past "false"
    }
    return value;
}

JsonValue parse_null(const char **json) {
    JsonValue value;
    value.type = J_NULL;
    *json += 4; // Skip past "null"
    return value;
}

JsonValue parse_value(const char **json) {
    skip_whitespace(json);
    JsonValue value;
    if (**json == '\"') {
        return parse_string(json);
    } else if (isdigit(**json) || **json == '-') {
        return parse_number(json);
    } else if (strncmp(*json, "true", 4) == 0 || strncmp(*json, "false", 5) == 0) {
        return parse_boolean(json);
    } else if (strncmp(*json, "null", 4) == 0) {
        return parse_null(json);
    } else {
        fprintf(stderr, "Unknown JSON value\n");
        exit(EXIT_FAILURE);
    }
}

JsonObject parse_object(const char **json) {
    JsonObject json_object;
    json_object.pair_count = 0;
    if (**json == '{') (*json)++; // Skip the opening brace
    while (**json && **json != '}') {
        skip_whitespace(json);
        JsonPair pair;
        if (**json != '\"') {
            fprintf(stderr, "Expected string key\n");
            exit(EXIT_FAILURE);
        }
        pair.value = parse_value(json); // Assuming the key is always a string
        strncpy(pair.key, pair.value.str_value, MAX_JSON_SIZE);
        if (pair.value.str_value) free(pair.value.str_value); // Free the string value after use

        skip_whitespace(json);
        if (**json != ':') {
            fprintf(stderr, "Expected ':' after key\n");
            exit(EXIT_FAILURE);
        }
        (*json)++; // Skip the colon

        pair.value = parse_value(json); // Parse the value
        json_object.pairs[json_object.pair_count++] = pair;

        skip_whitespace(json);
        if (**json == ',') (*json)++; // Move past the comma if there's another pair
    }
    if (**json == '}') (*json)++; // Skip the closing brace
    return json_object;
}

void print_json_object(JsonObject json_object) {
    printf("{\n");
    for (int i = 0; i < json_object.pair_count; i++) {
        printf("  \"%s\": ", json_object.pairs[i].key);
        JsonValue value = json_object.pairs[i].value;
        switch (value.type) {
            case J_STRING: printf("\"%s\"", value.str_value); break;
            case J_NUMBER: printf("%f", value.num_value); break;
            case J_BOOLEAN: printf(value.bool_value ? "true" : "false"); break;
            case J_NULL: printf("null"); break;
            default: break;
        }
        printf("%s\n", (i < json_object.pair_count - 1) ? "," : "");
    }
    printf("}\n");
}

int main() {
    const char *json_str = "{\"name\": \"John\", \"age\": 30, \"is_student\": false, \"friends\": null}";
    const char *json_ptr = json_str;
    
    printf("Let's parse some JSON, shall we? Party time!\n");
    
    JsonObject json_object = parse_object(&json_ptr);
    print_json_object(json_object);

    // Clean up dynamically allocated memory
    for (int i = 0; i < json_object.pair_count; i++) {
        if (json_object.pairs[i].value.type == J_STRING) {
            free(json_object.pairs[i].value.str_value);
        }
    }
    
    printf("Parsing complete. JSON, you're my new best friend!\n");

    return 0;
}