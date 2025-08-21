//Falcon-180B DATASET v1.0 Category: Building a XML Parser ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ELEMENTS 100
#define MAX_NAME_LENGTH 50
#define MAX_VALUE_LENGTH 200

typedef struct {
    char *name;
    char *value;
} element;

element *elements[MAX_ELEMENTS];
int num_elements = 0;

void add_element(char *name, char *value) {
    element *new_element = (element *)malloc(sizeof(element));
    new_element->name = strdup(name);
    new_element->value = strdup(value);
    elements[num_elements++] = new_element;
}

void print_elements() {
    for (int i = 0; i < num_elements; i++) {
        printf("Name: %s\nValue: %s\n", elements[i]->name, elements[i]->value);
    }
}

int main() {
    char input_buffer[MAX_VALUE_LENGTH];
    char *name = NULL, *value = NULL, *temp;
    int name_length = 0, value_length = 0;
    int in_name = 0, in_value = 0;

    while (fgets(input_buffer, MAX_VALUE_LENGTH, stdin)) {
        input_buffer[strcspn(input_buffer, "\n")] = '\0';
        temp = input_buffer;
        while (*temp) {
            if (isspace(*temp)) {
                if (in_name) {
                    name = strdup(temp);
                    in_name = 0;
                } else if (in_value) {
                    value = strdup(temp);
                    in_value = 0;
                }
            } else if (*temp == '<') {
                in_name = 1;
            } else if (*temp == '>') {
                in_value = 1;
            }
            temp++;
        }
        if (name && value) {
            add_element(name, value);
            name = NULL;
            value = NULL;
        }
    }

    print_elements();

    for (int i = 0; i < num_elements; i++) {
        free(elements[i]->name);
        free(elements[i]->value);
        free(elements[i]);
    }

    return 0;
}