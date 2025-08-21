//Falcon-180B DATASET v1.0 Category: Building a XML Parser ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ELEMENTS 1000

typedef struct element {
    char name[50];
    char value[200];
    struct element *next;
} element_t;

element_t *head = NULL;
element_t *tail = NULL;
int element_count = 0;

void add_element(char *name, char *value) {
    element_t *new_element = (element_t *)malloc(sizeof(element_t));
    strcpy(new_element->name, name);
    strcpy(new_element->value, value);
    new_element->next = NULL;

    if (head == NULL) {
        head = new_element;
        tail = new_element;
    } else {
        tail->next = new_element;
        tail = new_element;
    }

    element_count++;
}

void print_elements() {
    element_t *current = head;

    while (current!= NULL) {
        printf("%s: %s\n", current->name, current->value);
        current = current->next;
    }
}

int main() {
    char input_buffer[1000];
    char *token;
    char *name;
    char *value;

    printf("Enter XML data:\n");
    fgets(input_buffer, sizeof(input_buffer), stdin);

    token = strtok(input_buffer, "<");
    while (token!= NULL) {
        name = strtok(token, " ");
        value = strtok(NULL, ">");

        if (name!= NULL && value!= NULL) {
            add_element(name, value);
        }

        token = strtok(NULL, "<");
    }

    print_elements();

    return 0;
}