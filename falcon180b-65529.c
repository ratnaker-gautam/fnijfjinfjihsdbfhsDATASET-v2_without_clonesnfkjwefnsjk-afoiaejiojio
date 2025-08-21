//Falcon-180B DATASET v1.0 Category: Building a XML Parser ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ELEMENTS 1000
#define MAX_ELEMENT_NAME_LENGTH 100
#define MAX_ELEMENT_VALUE_LENGTH 1000

typedef struct element {
    char name[MAX_ELEMENT_NAME_LENGTH];
    char value[MAX_ELEMENT_VALUE_LENGTH];
} element_t;

typedef struct element_list {
    int count;
    element_t elements[MAX_ELEMENTS];
} element_list_t;

int element_list_init(element_list_t *list) {
    memset(list, 0, sizeof(element_list_t));
    return 0;
}

int element_list_add(element_list_t *list, const char *name, const char *value) {
    if (list->count >= MAX_ELEMENTS) {
        printf("Error: Maximum number of elements reached.\n");
        return -1;
    }

    strncpy(list->elements[list->count].name, name, MAX_ELEMENT_NAME_LENGTH);
    strncpy(list->elements[list->count].value, value, MAX_ELEMENT_VALUE_LENGTH);

    list->count++;

    return 0;
}

int element_list_print(const element_list_t *list) {
    for (int i = 0; i < list->count; i++) {
        printf("Name: %s\nValue: %s\n", list->elements[i].name, list->elements[i].value);
    }

    return 0;
}

int main() {
    element_list_t list;
    element_list_init(&list);

    element_list_add(&list, "name", "John Doe");
    element_list_add(&list, "age", "30");
    element_list_add(&list, "city", "New York");

    element_list_print(&list);

    return 0;
}