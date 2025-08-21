//Falcon-180B DATASET v1.0 Category: Building a XML Parser ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ELEMENTS 100
#define MAX_NAME_LENGTH 50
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

    strcpy(xml->elements[xml->num_elements].name, name);
    strcpy(xml->elements[xml->num_elements].value, value);
    xml->num_elements++;
}

void print_xml(xml_t *xml) {
    printf("<xml>\n");

    for (int i = 0; i < xml->num_elements; i++) {
        printf("\t<%s>%s</%s>\n", xml->elements[i].name, xml->elements[i].value, xml->elements[i].name);
    }

    printf("</xml>\n");
}

int main() {
    xml_t xml;
    xml.num_elements = 0;

    char buffer[MAX_VALUE_LENGTH];
    while (fgets(buffer, MAX_VALUE_LENGTH, stdin)!= NULL) {
        char *name = strtok(buffer, " ");
        char *value = strtok(NULL, " ");

        if (name == NULL || value == NULL) {
            printf("Error: Invalid input.\n");
            return 1;
        }

        add_element(&xml, name, value);
    }

    print_xml(&xml);

    return 0;
}