//Falcon-180B DATASET v1.0 Category: Building a XML Parser ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ELEMENTS 100
#define MAX_NAME_LENGTH 50
#define MAX_VALUE_LENGTH 200

typedef struct element {
    char *name;
    char *value;
    struct element *next;
} element_t;

element_t *head = NULL;

void add_element(char *name, char *value) {
    element_t *new_element = malloc(sizeof(element_t));
    new_element->name = strdup(name);
    new_element->value = strdup(value);
    new_element->next = NULL;

    if (head == NULL) {
        head = new_element;
    } else {
        element_t *current = head;
        while (current->next!= NULL) {
            current = current->next;
        }
        current->next = new_element;
    }
}

void print_elements() {
    element_t *current = head;
    while (current!= NULL) {
        printf("Name: %s, Value: %s\n", current->name, current->value);
        current = current->next;
    }
}

int main() {
    char xml_string[MAX_VALUE_LENGTH];
    printf("Enter XML string: ");
    fgets(xml_string, MAX_VALUE_LENGTH, stdin);

    char *token = strtok(xml_string, "<");
    while (token!= NULL) {
        char *name = strtok(token, " ");
        char *value = strtok(NULL, ">");

        if (name!= NULL && value!= NULL) {
            add_element(name, value);
        }

        token = strtok(NULL, "<");
    }

    print_elements();

    return 0;
}