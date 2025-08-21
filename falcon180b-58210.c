//Falcon-180B DATASET v1.0 Category: Building a XML Parser ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ELEMENTS 100
#define MAX_ELEMENT_VALUE_LENGTH 100

typedef struct {
    char *name;
    char *value;
} element_t;

element_t elements[MAX_ELEMENTS];
int num_elements = 0;

void add_element(char *name, char *value) {
    if (num_elements >= MAX_ELEMENTS) {
        printf("Error: Maximum number of elements reached.\n");
        return;
    }
    num_elements++;
    elements[num_elements - 1].name = strdup(name);
    elements[num_elements - 1].value = strdup(value);
}

void print_elements() {
    for (int i = 0; i < num_elements; i++) {
        printf("Element %d:\n", i + 1);
        printf("Name: %s\n", elements[i].name);
        printf("Value: %s\n", elements[i].value);
        printf("\n");
    }
}

int main() {
    char input[MAX_ELEMENT_VALUE_LENGTH];
    char *token;

    printf("Enter XML data:\n");
    fgets(input, MAX_ELEMENT_VALUE_LENGTH, stdin);

    token = strtok(input, "<");
    while (token!= NULL) {
        if (strncmp(token, "element", 7) == 0) {
            token = strtok(NULL, " ");
            char *name = token;
            token = strtok(NULL, " ");
            char *value = token;
            add_element(name, value);
        }
        token = strtok(NULL, "<");
    }

    print_elements();

    return 0;
}