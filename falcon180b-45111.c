//Falcon-180B DATASET v1.0 Category: Building a XML Parser ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ELEMENTS 1000
#define MAX_ELEMENT_SIZE 1000

typedef struct {
    char *name;
    char *value;
    struct element *next;
} element;

element *head = NULL;
int num_elements = 0;

void add_element(char *name, char *value) {
    element *new_element = (element *)malloc(sizeof(element));
    new_element->name = strdup(name);
    new_element->value = strdup(value);
    new_element->next = NULL;

    if (head == NULL) {
        head = new_element;
    } else {
        element *current = head;
        while (current->next!= NULL) {
            current = current->next;
        }
        current->next = new_element;
    }

    num_elements++;
}

void print_elements() {
    element *current = head;
    while (current!= NULL) {
        printf("%s: %s\n", current->name, current->value);
        current = current->next;
    }
}

int main() {
    char *xml_string = "<person>\n"
                        "  <name>John</name>\n"
                        "  <age>30</age>\n"
                        "  <city>New York</city>\n"
                        "</person>";

    char *current_pos = xml_string;
    char *start_pos = NULL;
    char *end_pos = NULL;

    while ((end_pos = strstr(current_pos, "</"))!= NULL && *(end_pos + 1) == '>') {
        start_pos = strstr(current_pos, "<");
        if (start_pos == NULL) {
            break;
        }

        char *name_end_pos = strchr(start_pos, '>');
        if (name_end_pos == NULL) {
            break;
        }

        *name_end_pos = '\0';
        char *name = start_pos + 1;

        start_pos = name_end_pos + 1;
        end_pos = strstr(start_pos, "</");
        if (end_pos == NULL) {
            break;
        }

        *end_pos = '\0';
        char *value = start_pos;

        add_element(name, value);

        current_pos = end_pos + 1;
    }

    print_elements();

    return 0;
}