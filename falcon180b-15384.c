//Falcon-180B DATASET v1.0 Category: Building a XML Parser ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ELEMENTS 100
#define MAX_NAME_LENGTH 50
#define MAX_VALUE_LENGTH 100

typedef struct element {
    char name[MAX_NAME_LENGTH];
    char value[MAX_VALUE_LENGTH];
    struct element *next;
} element;

element *head = NULL;

void add_element(char *name, char *value) {
    element *new_element = (element *)malloc(sizeof(element));
    if (new_element == NULL) {
        printf("Memory error\n");
        exit(1);
    }

    strcpy(new_element->name, name);
    strcpy(new_element->value, value);
    new_element->next = NULL;

    if (head == NULL) {
        head = new_element;
    } else {
        element *temp = head;
        while (temp->next!= NULL) {
            temp = temp->next;
        }
        temp->next = new_element;
    }
}

void print_elements() {
    element *temp = head;
    while (temp!= NULL) {
        printf("Name: %s, Value: %s\n", temp->name, temp->value);
        temp = temp->next;
    }
}

int main() {
    char xml_data[] = "<person>\n"
                       "  <name>John</name>\n"
                       "  <age>30</age>\n"
                       "  <city>New York</city>\n"
                       "</person>";

    char *token = strtok(xml_data, "<");
    while (token!= NULL) {
        char *name = strtok(token, ">");
        char *value = strtok(NULL, ">");

        if (name!= NULL && value!= NULL) {
            add_element(name, value);
        }

        token = strtok(NULL, "<");
    }

    print_elements();

    return 0;
}