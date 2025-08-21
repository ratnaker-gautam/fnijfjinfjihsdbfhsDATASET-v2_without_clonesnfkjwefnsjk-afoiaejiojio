//Falcon-180B DATASET v1.0 Category: Building a XML Parser ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ELEMENTS 100
#define MAX_NAME_LENGTH 50
#define MAX_VALUE_LENGTH 100

typedef struct element {
    char name[MAX_NAME_LENGTH];
    char value[MAX_VALUE_LENGTH];
} element_t;

typedef struct {
    int num_elements;
    element_t elements[MAX_ELEMENTS];
} xml_t;

void init_xml(xml_t* xml) {
    xml->num_elements = 0;
}

int add_element(xml_t* xml, const char* name, const char* value) {
    if (xml->num_elements >= MAX_ELEMENTS) {
        return -1;
    }

    strncpy(xml->elements[xml->num_elements].name, name, MAX_NAME_LENGTH);
    strncpy(xml->elements[xml->num_elements].value, value, MAX_VALUE_LENGTH);

    xml->num_elements++;

    return 0;
}

void print_xml(const xml_t* xml) {
    printf("<?xml version=\"1.0\"?>\n");
    printf("<root>\n");

    for (int i = 0; i < xml->num_elements; i++) {
        printf("  <%s>%s</%s>\n", xml->elements[i].name, xml->elements[i].value, xml->elements[i].name);
    }

    printf("</root>\n");
}

int main() {
    xml_t xml;
    init_xml(&xml);

    add_element(&xml, "name", "John Doe");
    add_element(&xml, "age", "30");
    add_element(&xml, "city", "New York");

    print_xml(&xml);

    return 0;
}