//Falcon-180B DATASET v1.0 Category: Building a XML Parser ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ELEMENTS 1000
#define MAX_NAME_LENGTH 100
#define MAX_VALUE_LENGTH 200

typedef struct {
    char name[MAX_NAME_LENGTH];
    char value[MAX_VALUE_LENGTH];
} element_t;

typedef struct {
    int num_elements;
    element_t elements[MAX_ELEMENTS];
} xml_t;

void add_element(xml_t *xml, char *name, char *value) {
    if (xml->num_elements >= MAX_ELEMENTS) {
        printf("Error: Maximum number of elements reached.\n");
        return;
    }

    strncpy(xml->elements[xml->num_elements].name, name, MAX_NAME_LENGTH);
    strncpy(xml->elements[xml->num_elements].value, value, MAX_VALUE_LENGTH);

    xml->num_elements++;
}

void print_elements(xml_t *xml) {
    printf("Number of elements: %d\n", xml->num_elements);

    for (int i = 0; i < xml->num_elements; i++) {
        printf("Name: %s\nValue: %s\n", xml->elements[i].name, xml->elements[i].value);
    }
}

int main() {
    char line[200];
    xml_t xml;

    xml.num_elements = 0;

    while (fgets(line, 200, stdin)) {
        if (strncmp(line, "<", 1) == 0) {
            char *name_start = line + 1;
            char *value_start = NULL;

            while (*name_start!= '=' && *name_start!= '>') {
                name_start++;
            }

            if (*name_start == '=') {
                value_start = name_start + 1;

                while (*value_start!= '>' && *value_start!= '\0') {
                    value_start++;
                }

                add_element(&xml, name_start, value_start);
            } else {
                add_element(&xml, name_start, NULL);
            }
        }
    }

    print_elements(&xml);

    return 0;
}