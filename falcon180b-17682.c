//Falcon-180B DATASET v1.0 Category: Building a XML Parser ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ELEMENTS 100
#define MAX_NAME_LENGTH 50
#define MAX_VALUE_LENGTH 200

typedef struct element_t {
    char name[MAX_NAME_LENGTH];
    char value[MAX_VALUE_LENGTH];
} element_t;

typedef struct xml_t {
    int num_elements;
    element_t elements[MAX_ELEMENTS];
} xml_t;

void init_xml(xml_t *xml) {
    xml->num_elements = 0;
}

void add_element(xml_t *xml, const char *name, const char *value) {
    if (xml->num_elements >= MAX_ELEMENTS) {
        printf("Error: too many elements\n");
        return;
    }

    strncpy(xml->elements[xml->num_elements].name, name, MAX_NAME_LENGTH);
    strncpy(xml->elements[xml->num_elements].value, value, MAX_VALUE_LENGTH);

    xml->num_elements++;
}

void print_xml(const xml_t *xml) {
    printf("<xml>\n");

    for (int i = 0; i < xml->num_elements; i++) {
        printf("  <%s>%s</%s>\n", xml->elements[i].name, xml->elements[i].value, xml->elements[i].name);
    }

    printf("</xml>\n");
}

int main() {
    xml_t xml;

    init_xml(&xml);

    add_element(&xml, "name", "John");
    add_element(&xml, "age", "30");
    add_element(&xml, "city", "New York");

    print_xml(&xml);

    return 0;
}