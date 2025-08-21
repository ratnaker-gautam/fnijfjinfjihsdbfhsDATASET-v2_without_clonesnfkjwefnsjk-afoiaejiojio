//Falcon-180B DATASET v1.0 Category: Building a XML Parser ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ELEMENTS 100
#define MAX_NAME_LEN 50
#define MAX_VALUE_LEN 250

typedef struct element_s {
    char name[MAX_NAME_LEN];
    char value[MAX_VALUE_LEN];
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
        fprintf(stderr, "Error: Maximum number of elements reached.\n");
        return -1;
    }

    element_t* new_element = &xml->elements[xml->num_elements];
    strcpy(new_element->name, name);
    strcpy(new_element->value, value);

    xml->num_elements++;

    return 0;
}

void print_xml(const xml_t* xml) {
    printf("<xml>\n");

    for (int i = 0; i < xml->num_elements; i++) {
        const element_t* element = &xml->elements[i];
        printf("  <%s>%s</%s>\n", element->name, element->value, element->name);
    }

    printf("</xml>\n");
}

int main() {
    xml_t xml;
    init_xml(&xml);

    add_element(&xml, "name", "Sherlock Holmes");
    add_element(&xml, "profession", "Detective");
    add_element(&xml, "address", "221B Baker Street, London");

    print_xml(&xml);

    return 0;
}