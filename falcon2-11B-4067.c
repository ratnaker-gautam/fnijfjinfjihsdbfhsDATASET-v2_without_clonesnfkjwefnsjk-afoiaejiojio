//Falcon2-11B DATASET v1.0 Category: Building a JSON Parser ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define JSON_BUF_SIZE 4096
#define JSON_OBJ_DELIMITER '{'
#define JSON_ARRAY_DELIMITER '['
#define JSON_OBJECT_VALUE_DELIMITER ':'
#define JSON_ARRAY_VALUE_DELIMITER ','
#define JSON_OBJECT_DELIMITER_LENGTH 1
#define JSON_ARRAY_DELIMITER_LENGTH 1
#define JSON_OBJECT_VALUE_DELIMITER_LENGTH 1
#define JSON_ARRAY_VALUE_DELIMITER_LENGTH 1

typedef struct json_token {
    char type;
    char *value;
} json_token;

typedef struct json_object {
    json_token *keys;
    json_token *values;
    int num_keys;
    int num_values;
} json_object;

typedef struct json_array {
    json_token *values;
    int num_values;
} json_array;

json_object *create_json_object(int num_keys, int num_values) {
    json_object *obj = malloc(sizeof(json_object));
    obj->num_keys = num_keys;
    obj->num_values = num_values;
    obj->keys = malloc(num_keys * sizeof(json_token));
    obj->values = malloc(num_values * sizeof(json_token));
    return obj;
}

json_array *create_json_array(int num_values) {
    json_array *arr = malloc(sizeof(json_array));
    arr->num_values = num_values;
    arr->values = malloc(num_values * sizeof(json_token));
    return arr;
}

void free_json_object(json_object *obj) {
    free(obj->keys);
    free(obj->values);
    free(obj);
}

void free_json_array(json_array *arr) {
    free(arr->values);
    free(arr);
}

void print_json_object(json_object *obj) {
    int i = 0;
    for (; i < obj->num_keys; i++) {
        printf("%s: %s\n", obj->keys[i].value, obj->values[i].value);
    }
}

void print_json_array(json_array *arr) {
    int i = 0;
    for (; i < arr->num_values; i++) {
        printf("%s\n", arr->values[i].value);
    }
}

json_token *read_token(FILE *file) {
    char buffer[JSON_BUF_SIZE];
    int len = fread(buffer, sizeof(char), JSON_BUF_SIZE, file);
    if (len == 0) {
        return NULL;
    }
    buffer[len] = '\0';
    json_token *token = malloc(sizeof(json_token));
    token->type = '\0';
    token->value = strdup(buffer);
    return token;
}

json_object *parse_json_object(FILE *file) {
    json_object *obj = create_json_object(0, 0);
    json_token *key = read_token(file);
    if (key == NULL) {
        return NULL;
    }
    if (key->type!= JSON_OBJECT_VALUE_DELIMITER) {
        obj->num_keys++;
        obj->keys[obj->num_keys - 1].type = JSON_OBJECT_VALUE_DELIMITER;
        obj->keys[obj->num_keys - 1].value = strdup(key->value);
        key = read_token(file);
        if (key == NULL) {
            return NULL;
        }
    } else {
        obj->num_keys++;
        obj->keys[obj->num_keys - 1].type = JSON_OBJECT_VALUE_DELIMITER;
        obj->keys[obj->num_keys - 1].value = strdup(key->value);
        key = read_token(file);
        if (key == NULL) {
            return NULL;
        }
    }
    json_token *value = read_token(file);
    if (value == NULL) {
        return NULL;
    }
    if (value->type == JSON_OBJECT_VALUE_DELIMITER) {
        obj->num_values++;
        obj->values[obj->num_values - 1].type = JSON_OBJECT_VALUE_DELIMITER;
        obj->values[obj->num_values - 1].value = strdup(value->value);
        value = read_token(file);
        if (value == NULL) {
            return NULL;
        }
    } else {
        obj->num_values++;
        obj->values[obj->num_values - 1].type = JSON_OBJECT_VALUE_DELIMITER;
        obj->values[obj->num_values - 1].value = strdup(value->value);
        value = read_token(file);
        if (value == NULL) {
            return NULL;
        }
    }
    return obj;
}

json_array *parse_json_array(FILE *file) {
    json_array *arr = create_json_array(0);
    json_token *value = read_token(file);
    if (value == NULL) {
        return NULL;
    }
    if (value->type!= JSON_ARRAY_VALUE_DELIMITER) {
        arr->num_values++;
        arr->values[arr->num_values - 1].type = JSON_ARRAY_VALUE_DELIMITER;
        arr->values[arr->num_values - 1].value = strdup(value->value);
        value = read_token(file);
        if (value == NULL) {
            return NULL;
        }
    } else {
        arr->num_values++;
        arr->values[arr->num_values - 1].type = JSON_ARRAY_VALUE_DELIMITER;
        arr->values[arr->num_values - 1].value = strdup(value->value);
        value = read_token(file);
        if (value == NULL) {
            return NULL;
        }
    }
    while (value!= NULL) {
        arr->num_values++;
        arr->values[arr->num_values - 1].type = JSON_ARRAY_VALUE_DELIMITER;
        arr->values[arr->num_values - 1].value = strdup(value->value);
        value = read_token(file);
        if (value == NULL) {
            return NULL;
        }
    }
    return arr;
}

int main() {
    FILE *file = fopen("input.json", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    json_object *obj = parse_json_object(file);
    if (obj == NULL) {
        printf("Error parsing JSON object.\n");
        return 1;
    }

    json_array *arr = parse_json_array(file);
    if (arr == NULL) {
        printf("Error parsing JSON array.\n");
        return 1;
    }

    print_json_object(obj);
    print_json_array(arr);

    free_json_object(obj);
    free_json_array(arr);
    fclose(file);
    return 0;
}