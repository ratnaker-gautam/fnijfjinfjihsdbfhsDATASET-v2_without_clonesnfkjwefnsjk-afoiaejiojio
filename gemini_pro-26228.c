//GEMINI-pro DATASET v1.0 Category: Building a JSON Parser ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_JSON_STRING_LENGTH 1024

typedef struct {
    char *key;
    char *value;
} json_pair;

typedef struct {
    int size;
    json_pair *pairs;
} json_object;

typedef struct {
    int size;
    char **values;
} json_array;

typedef enum {
    JSON_TYPE_OBJECT,
    JSON_TYPE_ARRAY,
    JSON_TYPE_STRING,
    JSON_TYPE_NUMBER,
    JSON_TYPE_BOOLEAN,
    JSON_TYPE_NULL
} json_type;

typedef struct {
    json_type type;
    union {
        json_object *object;
        json_array *array;
        char *string;
        double number;
        int boolean;
    } value;
} json_value;

json_value *json_parse(char *json_string);
void json_print(json_value *json);
void json_free(json_value *json);

int main() {
    char json_string[] = "{\"name\": \"John Doe\", \"age\": 30, \"hobbies\": [\"reading\", \"writing\", \"coding\"]}";

    json_value *json = json_parse(json_string);
    json_print(json);
    json_free(json);

    return 0;
}

json_value *json_parse(char *json_string) {
    if (json_string == NULL || strlen(json_string) == 0) {
        return NULL;
    }

    json_value *json = malloc(sizeof(json_value));
    json->type = JSON_TYPE_OBJECT;
    json->value.object = malloc(sizeof(json_object));
    json->value.object->size = 0;
    json->value.object->pairs = NULL;

    int start_index = 0;
    int end_index = 0;
    int quote_count = 0;

    while (1) {
        // Find the next start index
        while (json_string[start_index] != '{' && json_string[start_index] != '[' && json_string[start_index] != '\0') {
            start_index++;
        }

        if (json_string[start_index] == '\0') {
            break;
        }

        // Find the next end index
        if (json_string[start_index] == '{') {
            end_index = strchr(json_string + start_index + 1, '}');
        } else if (json_string[start_index] == '[') {
            end_index = strchr(json_string + start_index + 1, ']');
        }

        if (end_index == NULL) {
            printf("Error: Unterminated JSON string\n");
            free(json);
            return NULL;
        }

        // Parse the substring
        char *substring = strndup(json_string + start_index + 1, end_index - start_index - 1);
        json_value *value = json_parse(substring);
        free(substring);

        // Add the value to the object or array
        if (json->type == JSON_TYPE_OBJECT) {
            json->value.object->pairs = realloc(json->value.object->pairs, sizeof(json_pair) * (json->value.object->size + 1));
            json->value.object->pairs[json->value.object->size].key = strdup(substring);
            json->value.object->pairs[json->value.object->size].value = value;
            json->value.object->size++;
        } else if (json->type == JSON_TYPE_ARRAY) {
            json->value.array->values = realloc(json->value.array->values, sizeof(char *) * (json->value.array->size + 1));
            json->value.array->values[json->value.array->size] = value;
            json->value.array->size++;
        }

        // Update the start index
        start_index = end_index + 1;
    }

    return json;
}

void json_print(json_value *json) {
    if (json == NULL) {
        printf("Error: Null JSON value\n");
        return;
    }

    switch (json->type) {
        case JSON_TYPE_OBJECT:
            printf("{");
            for (int i = 0; i < json->value.object->size; i++) {
                printf("\"%s\": ", json->value.object->pairs[i].key);
                json_print(json->value.object->pairs[i].value);
                if (i < json->value.object->size - 1) {
                    printf(", ");
                }
            }
            printf("}");
            break;
        case JSON_TYPE_ARRAY:
            printf("[");
            for (int i = 0; i < json->value.array->size; i++) {
                json_print(json->value.array->values[i]);
                if (i < json->value.array->size - 1) {
                    printf(", ");
                }
            }
            printf("]");
            break;
        case JSON_TYPE_STRING:
            printf("\"%s\"", json->value.string);
            break;
        case JSON_TYPE_NUMBER:
            printf("%f", json->value.number);
            break;
        case JSON_TYPE_BOOLEAN:
            printf("%s", json->value.boolean ? "true" : "false");
            break;
        case JSON_TYPE_NULL:
            printf("null");
            break;
    }
}

void json_free(json_value *json) {
    if (json == NULL) {
        return;
    }

    switch (json->type) {
        case JSON_TYPE_OBJECT:
            for (int i = 0; i < json->value.object->size; i++) {
                free(json->value.object->pairs[i].key);
                json_free(json->value.object->pairs[i].value);
            }
            free(json->value.object->pairs);
            free(json->value.object);
            break;
        case JSON_TYPE_ARRAY:
            for (int i = 0; i < json->value.array->size; i++) {
                json_free(json->value.array->values[i]);
            }
            free(json->value.array->values);
            free(json->value.array);
            break;
        case JSON_TYPE_STRING:
            free(json->value.string);
            break;
    }

    free(json);
}