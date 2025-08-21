//Falcon-180B DATASET v1.0 Category: Building a XML Parser ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ELEMENTS 1000
#define MAX_ELEMENT_NAME_LEN 100
#define MAX_ELEMENT_VALUE_LEN 1000

typedef struct element {
    char name[MAX_ELEMENT_NAME_LEN];
    char value[MAX_ELEMENT_VALUE_LEN];
    struct element *next;
} element;

element *head = NULL;
element *tail = NULL;
int num_elements = 0;

void add_element(char *name, char *value) {
    element *new_element = (element *) malloc(sizeof(element));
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

    num_elements++;
}

void print_elements() {
    element *current = head;

    while (current!= NULL) {
        printf("Name: %s\nValue: %s\n", current->name, current->value);
        current = current->next;
    }
}

int main() {
    char xml_data[MAX_ELEMENTS];
    int i = 0;

    // Example XML data
    strcpy(xml_data, "<root>\n");
    strcat(xml_data, "  <element name=\"name1\">value1</element>\n");
    strcat(xml_data, "  <element name=\"name2\">value2</element>\n");
    strcat(xml_data, "  <element name=\"name3\">value3</element>\n");
    strcat(xml_data, "</root>\n");

    char *token = strtok(xml_data, " >");
    while (token!= NULL) {
        char *name = strtok(token, " ");
        char *value = strtok(NULL, "\n");

        if (name!= NULL && value!= NULL) {
            add_element(name, value);
        }

        token = strtok(NULL, "\n");
        i++;
    }

    printf("Number of elements: %d\n", num_elements);
    print_elements();

    return 0;
}