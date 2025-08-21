//Falcon-180B DATASET v1.0 Category: Building a XML Parser ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ELEMENTS 1000
#define MAX_NAME_LENGTH 100
#define MAX_VALUE_LENGTH 1000

typedef struct element {
    char name[MAX_NAME_LENGTH];
    char value[MAX_VALUE_LENGTH];
} element;

int num_elements = 0;
element *elements = NULL;

void init() {
    num_elements = 0;
    elements = NULL;
}

void add_element(char *name, char *value) {
    if (num_elements >= MAX_ELEMENTS) {
        printf("Error: maximum number of elements reached\n");
        return;
    }

    num_elements++;
    elements = realloc(elements, sizeof(element) * num_elements);

    strcpy(elements[num_elements - 1].name, name);
    strcpy(elements[num_elements - 1].value, value);
}

void print_elements() {
    int i;

    for (i = 0; i < num_elements; i++) {
        printf("Name: %s\nValue: %s\n", elements[i].name, elements[i].value);
    }
}

void free_memory() {
    int i;

    for (i = 0; i < num_elements; i++) {
        free(elements[i].name);
        free(elements[i].value);
    }

    free(elements);
}

int main() {
    char buffer[1000];
    char *name = NULL;
    char *value = NULL;
    char *token = NULL;
    int i;

    init();

    printf("Enter XML data:\n");
    fgets(buffer, sizeof(buffer), stdin);

    token = strtok(buffer, "<");
    while (token!= NULL) {
        if (strncmp(token, "<element", 8) == 0) {
            name = strtok(token, " ");
            value = strtok(NULL, " ");

            if (name == NULL || value == NULL) {
                printf("Error: invalid XML data\n");
                free_memory();
                return 1;
            }

            add_element(name, value);
        }

        token = strtok(NULL, "<");
    }

    print_elements();

    free_memory();

    return 0;
}