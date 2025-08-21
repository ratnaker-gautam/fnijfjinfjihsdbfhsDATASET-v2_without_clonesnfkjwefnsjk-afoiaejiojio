//Falcon-180B DATASET v1.0 Category: Building a XML Parser ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ELEMENTS 100

typedef struct element {
    char *name;
    char *value;
    struct element *next;
} element_t;

typedef struct {
    element_t *head;
    int count;
} element_list_t;

element_t *create_element(char *name, char *value) {
    element_t *element = malloc(sizeof(element_t));
    element->name = strdup(name);
    element->value = strdup(value);
    element->next = NULL;
    return element;
}

void add_element(element_list_t *list, element_t *element) {
    if (list->head == NULL) {
        list->head = element;
    } else {
        element_t *current = list->head;
        while (current->next!= NULL) {
            current = current->next;
        }
        current->next = element;
    }
    list->count++;
}

void print_elements(element_list_t *list) {
    element_t *current = list->head;
    while (current!= NULL) {
        printf("Name: %s, Value: %s\n", current->name, current->value);
        current = current->next;
    }
}

void destroy_elements(element_list_t *list) {
    element_t *current = list->head;
    while (current!= NULL) {
        free(current->name);
        free(current->value);
        free(current);
        current = current->next;
    }
    list->head = NULL;
    list->count = 0;
}

int main() {
    FILE *file = fopen("example.xml", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    char buffer[MAX_ELEMENTS];
    element_list_t list = {NULL, 0};

    while (fgets(buffer, MAX_ELEMENTS, file)!= NULL) {
        char *name = strtok(buffer, " \t\n\r\f\v");
        char *value = strtok(NULL, " \t\n\r\f\v");

        if (name == NULL || value == NULL) {
            continue;
        }

        element_t *element = create_element(name, value);
        add_element(&list, element);
    }

    fclose(file);
    print_elements(&list);
    destroy_elements(&list);

    return 0;
}