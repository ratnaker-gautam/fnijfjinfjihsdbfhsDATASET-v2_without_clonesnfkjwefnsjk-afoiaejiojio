//Falcon-180B DATASET v1.0 Category: Building a XML Parser ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ELEMENTS 100
#define MAX_NAME_LEN 50
#define MAX_VALUE_LEN 200

typedef struct {
    char name[MAX_NAME_LEN];
    char value[MAX_VALUE_LEN];
} element_t;

typedef struct {
    int size;
    element_t *elements;
} array_t;

void init_array(array_t *array) {
    array->size = 0;
    array->elements = NULL;
}

void add_element(array_t *array, char *name, char *value) {
    if (array->size >= MAX_ELEMENTS) {
        printf("Error: Array is full\n");
        return;
    }

    element_t *element = (element_t*) malloc(sizeof(element_t));
    if (element == NULL) {
        printf("Error: Memory allocation failed\n");
        return;
    }

    strncpy(element->name, name, MAX_NAME_LEN);
    strncpy(element->value, value, MAX_VALUE_LEN);

    array->elements = (element_t*) realloc(array->elements, sizeof(element_t) * (array->size + 1));
    if (array->elements == NULL) {
        printf("Error: Memory allocation failed\n");
        free(element);
        return;
    }

    array->elements[array->size++] = *element;
    free(element);
}

void print_array(array_t *array) {
    printf("<Array>\n");
    for (int i = 0; i < array->size; i++) {
        printf("<Element>\n");
        printf("<Name>%s</Name>\n", array->elements[i].name);
        printf("<Value>%s</Value>\n", array->elements[i].value);
        printf("</Element>\n");
    }
    printf("</Array>\n");
}

int main() {
    array_t array;
    init_array(&array);

    add_element(&array, "Name", "John");
    add_element(&array, "Age", "30");
    add_element(&array, "Gender", "Male");

    print_array(&array);

    return 0;
}