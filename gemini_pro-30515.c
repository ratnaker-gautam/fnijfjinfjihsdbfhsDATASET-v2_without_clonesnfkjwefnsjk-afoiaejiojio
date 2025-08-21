//GEMINI-pro DATASET v1.0 Category: Building a JSON Parser ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct json_value {
    int type;
    union {
        char *string;
        double number;
        struct json_value *array;
        struct json_value *object;
    } data;
} json_value;

enum json_type {
    JSON_NULL,
    JSON_STRING,
    JSON_NUMBER,
    JSON_ARRAY,
    JSON_OBJECT
};

json_value *json_parse(const char *json);
void json_free(json_value *value);

int main() {
    const char *json_string = "{\"name\": \"John Doe\", \"age\": 30, \"occupation\": \"Software Engineer\"}";
    json_value *json = json_parse(json_string);
    if (json == NULL) {
        fprintf(stderr, "Error parsing JSON\n");
        return 1;
    }
    printf("Name: %s\n", json->data.object->data.object[0].data.string);
    printf("Age: %f\n", json->data.object->data.object[1].data.number);
    printf("Occupation: %s\n", json->data.object->data.object[2].data.string);
    json_free(json);
    return 0;
}

json_value *json_parse(const char *json) {
    json_value *value = malloc(sizeof(json_value));
    if (value == NULL) {
        return NULL;
    }
    if (json[0] == '"') {
        value->type = JSON_STRING;
        value->data.string = malloc(strlen(json) - 2);
        if (value->data.string == NULL) {
            free(value);
            return NULL;
        }
        strncpy(value->data.string, json + 1, strlen(json) - 2);
        value->data.string[strlen(json) - 2] = '\0';
    } else if (json[0] == '{' || json[0] == '[') {
        if (json[0] == '{') {
            value->type = JSON_OBJECT;
            value->data.object = malloc(sizeof(json_value) * 2);
            if (value->data.object == NULL) {
                free(value);
                return NULL;
            }
            value->data.object[0].type = JSON_STRING;
            value->data.object[0].data.string = malloc(strlen(json) - 2);
            if (value->data.object[0].data.string == NULL) {
                free(value);
                return NULL;
            }
            strncpy(value->data.object[0].data.string, json + 1, strlen(json) - 2);
            value->data.object[0].data.string[strlen(json) - 2] = '\0';
            value->data.object[1].type = JSON_NULL;
        } else {
            value->type = JSON_ARRAY;
            value->data.array = malloc(sizeof(json_value) * 2);
            if (value->data.array == NULL) {
                free(value);
                return NULL;
            }
            value->data.array[0].type = JSON_NULL;
            value->data.array[1].type = JSON_NULL;
        }
    } else {
        value->type = JSON_NUMBER;
        value->data.number = atof(json);
    }
    return value;
}

void json_free(json_value *value) {
    switch (value->type) {
        case JSON_STRING:
            free(value->data.string);
            break;
        case JSON_OBJECT:
            free(value->data.object[0].data.string);
            free(value->data.object);
            break;
        case JSON_ARRAY:
            free(value->data.array);
            break;
        case JSON_NUMBER:
            break;
        default:
            break;
    }
    free(value);
}