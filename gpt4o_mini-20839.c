//GPT-4o-mini DATASET v1.0 Category: Building a JSON Parser ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct json_element {
    char *key;
    char *value;
    struct json_element *next;
} json_element;

json_element *create_json_element(const char *key, const char *value) {
    json_element *element = (json_element *)malloc(sizeof(json_element));
    if (!element) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    
    element->key = strdup(key);
    element->value = strdup(value);
    element->next = NULL;
    return element;
}

void free_json_element(json_element *element) {
    free(element->key);
    free(element->value);
    free(element);
}

typedef struct json_object {
    json_element *head;
} json_object;

json_object *create_json_object() {
    json_object *obj = (json_object *)malloc(sizeof(json_object));
    if (!obj) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    
    obj->head = NULL;
    return obj;
}

void add_element(json_object *obj, const char *key, const char *value) {
    json_element *new_element = create_json_element(key, value);
    new_element->next = obj->head;
    obj->head = new_element;
}

void free_json_object(json_object *obj) {
    json_element *current = obj->head;
    json_element *next;
    
    while (current != NULL) {
        next = current->next;
        free_json_element(current);
        current = next;
    }
    free(obj);
}

void print_json_object(json_object *obj) {
    json_element *current = obj->head;
    printf("{\n");
    
    while (current != NULL) {
        printf("  \"%s\": \"%s\"", current->key, current->value);
        current = current->next;
        if (current != NULL) {
            printf(",\n");
        }
    }
    printf("\n}\n");
}

void skip_whitespace(const char **ptr) {
    while (isspace(**ptr)) {
        (*ptr)++;
    }
}

char *read_string(const char **ptr) {
    const char *start = ++(*ptr);
    while (**ptr != '"' && **ptr != '\0') {
        (*ptr)++;
    }
    size_t length = *ptr - start;
    char *string = (char *)malloc(length + 1);
    strncpy(string, start, length);
    string[length] = '\0';
    (*ptr)++;
    return string;
}

json_object *parse_json(const char *json) {
    json_object *obj = create_json_object();
    const char *ptr = json;

    while (*ptr) {
        skip_whitespace(&ptr);
        if (*ptr == '"') {
            char *key = read_string(&ptr);
            skip_whitespace(&ptr);
            
            if (*ptr != ':') {
                free(key);
                fprintf(stderr, "Expected ':' after key\n");
                free_json_object(obj);
                return NULL;
            }
            ptr++; // skip ':'
            skip_whitespace(&ptr);
            
            if (*ptr != '"') {
                free(key);
                fprintf(stderr, "Expected '\"' before value\n");
                free_json_object(obj);
                return NULL;
            }
            char *value = read_string(&ptr);
            add_element(obj, key, value);
            free(key);
            free(value);
        }
        skip_whitespace(&ptr);
    }
    
    return obj;
}

int main() {
    const char *json_string = "{\"name\":\"John\", \"age\":\"30\", \"city\":\"New York\"}";
    
    json_object *parsed_json = parse_json(json_string);
    if (parsed_json != NULL) {
        print_json_object(parsed_json);
        free_json_object(parsed_json);
    }

    return 0;
}