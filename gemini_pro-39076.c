//GEMINI-pro DATASET v1.0 Category: Building a JSON Parser ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct json_value {
    enum { JSON_NULL, JSON_BOOL, JSON_NUMBER, JSON_STRING, JSON_ARRAY, JSON_OBJECT } type;
    union {
        int boolean;
        double number;
        char *string;
        struct json_value **array;
        int array_size;
        struct json_object_entry **object;
        int object_size;
    } value;
} json_value;

typedef struct json_object_entry {
    char *key;
    json_value *value;
} json_object_entry;

json_value *json_parse(const char *string) {
    json_value *value = malloc(sizeof(json_value));
    if (!value) return NULL;

    switch (*string) {
        case 'n':
            value->type = JSON_NULL;
            return value;
        case 't':
        case 'f':
            value->type = JSON_BOOL;
            value->value.boolean = (*string == 't');
            return value;
        case '"':
            value->type = JSON_STRING;
            value->value.string = strdup(string + 1);
            return value;
        case '[':
            value->type = JSON_ARRAY;
            value->value.array = NULL;
            value->value.array_size = 0;
            return value;
        case '{':
            value->type = JSON_OBJECT;
            value->value.object = NULL;
            value->value.object_size = 0;
            return value;
        default:
            free(value);
            return NULL;
    }
}

void json_free(json_value *value) {
    switch (value->type) {
        case JSON_STRING:
            free(value->value.string);
            break;
        case JSON_ARRAY:
            for (int i = 0; i < value->value.array_size; i++) {
                json_free(value->value.array[i]);
            }
            free(value->value.array);
            break;
        case JSON_OBJECT:
            for (int i = 0; i < value->value.object_size; i++) {
                free(value->value.object[i]->key);
                json_free(value->value.object[i]->value);
            }
            free(value->value.object);
            break;
    }
    free(value);
}

void json_print(json_value *value, int indent) {
    switch (value->type) {
        case JSON_NULL:
            printf("null");
            break;
        case JSON_BOOL:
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
            for (int i = 0; i < value->value.array_size; i++) {
                if (i > 0) printf(", ");
                json_print(value->value.array[i], indent + 1);
            }
            printf("]");
            break;
        case JSON_OBJECT:
            printf("{");
            for (int i = 0; i < value->value.object_size; i++) {
                if (i > 0) printf(", ");
                printf("\"%s\": ", value->value.object[i]->key);
                json_print(value->value.object[i]->value, indent + 1);
            }
            printf("}");
            break;
    }
}

int main() {
    const char *json_string = "{\"name\": \"John Doe\", \"age\": 30, \"children\": [\"Alice\", \"Bob\"]}";
    json_value *json = json_parse(json_string);
    if (!json) {
        printf("Error parsing JSON string\n");
        return 1;
    }

    json_print(json, 0);
    printf("\n");

    json_free(json);

    return 0;
}