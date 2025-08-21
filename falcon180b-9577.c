//Falcon-180B DATASET v1.0 Category: Building a XML Parser ; Style: imaginative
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

void init_xml(xml_t *xml) {
    xml->num_elements = 0;
}

int add_element(xml_t *xml, char *name, char *value) {
    if (xml->num_elements >= MAX_ELEMENTS) {
        printf("Error: Maximum number of elements reached.\n");
        return -1;
    }

    strcpy(xml->elements[xml->num_elements].name, name);
    strcpy(xml->elements[xml->num_elements].value, value);

    xml->num_elements++;

    return 0;
}

int main() {
    char xml_string[10000];
    xml_t xml;

    init_xml(&xml);

    printf("Enter XML string:\n");
    fgets(xml_string, 10000, stdin);

    char *token = strtok(xml_string, "<");
    while (token!= NULL) {
        char *name = strtok(token, " ");
        char *value = strtok(NULL, " ");

        if (name == NULL || value == NULL) {
            printf("Error: Invalid XML format.\n");
            exit(1);
        }

        add_element(&xml, name, value);

        token = strtok(NULL, "<");
    }

    printf("XML elements:\n");
    for (int i = 0; i < xml.num_elements; i++) {
        printf("%s: %s\n", xml.elements[i].name, xml.elements[i].value);
    }

    return 0;
}