//Falcon-180B DATASET v1.0 Category: Building a XML Parser ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ELEMENTS 100
#define MAX_NAME_LENGTH 50
#define MAX_VALUE_LENGTH 200

typedef struct {
    char name[MAX_NAME_LENGTH];
    char value[MAX_VALUE_LENGTH];
} element_t;

typedef struct {
    int size;
    element_t elements[MAX_ELEMENTS];
} xml_t;

xml_t* create_xml() {
    xml_t* xml = (xml_t*)malloc(sizeof(xml_t));
    if (xml == NULL) {
        printf("Error: could not allocate memory for XML object.\n");
        exit(1);
    }
    xml->size = 0;
    return xml;
}

void add_element(xml_t* xml, char* name, char* value) {
    if (xml->size >= MAX_ELEMENTS) {
        printf("Error: XML object is full.\n");
        exit(1);
    }
    strncpy(xml->elements[xml->size].name, name, MAX_NAME_LENGTH);
    strncpy(xml->elements[xml->size].value, value, MAX_VALUE_LENGTH);
    xml->size++;
}

void print_xml(xml_t* xml) {
    printf("<xml>\n");
    for (int i = 0; i < xml->size; i++) {
        printf("  <%s>%s</%s>\n", xml->elements[i].name, xml->elements[i].value, xml->elements[i].name);
    }
    printf("</xml>\n");
}

int main() {
    xml_t* xml = create_xml();
    add_element(xml, "name", "John Doe");
    add_element(xml, "age", "30");
    add_element(xml, "city", "New York");
    print_xml(xml);
    free(xml);
    return 0;
}