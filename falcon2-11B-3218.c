//Falcon2-11B DATASET v1.0 Category: Building a JSON Parser ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>

#define BUFFER_SIZE 1024
#define KEY_SEPARATOR ':'
#define VALUE_SEPARATOR '='
#define MAX_KEY_LENGTH 100
#define MAX_VALUE_LENGTH 1000

typedef struct {
    char* key;
    char* value;
} json_t;

json_t* parse_json(const char* json_str) {
    json_t* json = (json_t*)malloc(sizeof(json_t));
    char buffer[BUFFER_SIZE];
    int key_index = 0, value_index = 0;

    strncpy(buffer, json_str, BUFFER_SIZE);
    while (key_index < strlen(buffer)) {
        if (buffer[key_index] == KEY_SEPARATOR || strchr(buffer + key_index, '}')!= NULL) {
            json->key = (char*)malloc(MAX_KEY_LENGTH);
            json->value = (char*)malloc(MAX_VALUE_LENGTH);

            strncpy(json->key, buffer + key_index + 1, MAX_KEY_LENGTH - 1);
            json->key[MAX_KEY_LENGTH - 1] = '\0';
            strncpy(json->value, buffer + key_index + 1, MAX_VALUE_LENGTH);
            json->value[MAX_VALUE_LENGTH - 1] = '\0';

            key_index += strlen(json->key) + 1;
            value_index += strlen(json->value);

            json->key = realloc(json->key, strlen(json->key) + 1);
            json->value = realloc(json->value, strlen(json->value) + 1);

            if (strchr(json->key, ':')!= NULL || strchr(json->value, ':')!= NULL) {
                return NULL;
            }

            key_index++;
            value_index++;
        } else {
            if (buffer[key_index] == VALUE_SEPARATOR) {
                key_index++;
            } else if (isalnum(buffer[key_index])) {
                json->key = realloc(json->key, strlen(json->key) + 1);
                json->key[strlen(json->key) - 1] = '\0';
                strncat(json->key, &buffer[key_index], MAX_KEY_LENGTH - strlen(json->key) - 1);
                key_index += strlen(&buffer[key_index]) + 1;
            } else if (isdigit(buffer[key_index])) {
                json->value = realloc(json->value, strlen(json->value) + 1);
                json->value[strlen(json->value) - 1] = '\0';
                strncat(json->value, &buffer[key_index], MAX_VALUE_LENGTH - strlen(json->value) - 1);
                key_index += strlen(&buffer[key_index]) + 1;
            }
        }
    }

    if (key_index!= strlen(buffer)) {
        free(json);
        return NULL;
    }

    return json;
}

void print_json(json_t* json) {
    if (json == NULL) {
        printf("Error: Invalid JSON structure\n");
        return;
    }

    printf("%s = \"%s\"\n", json->key, json->value);
}

int main() {
    const char* json_str = "{\"name\": \"John\", \"age\": 30, \"city\": \"New York\"}";

    json_t* json = parse_json(json_str);
    if (json!= NULL) {
        print_json(json);
        free(json);
    }

    return 0;
}