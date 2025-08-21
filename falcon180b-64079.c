//Falcon-180B DATASET v1.0 Category: Building a XML Parser ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ELEMENTS 1000
#define MAX_ATTRIBUTE_LENGTH 50
#define MAX_VALUE_LENGTH 200

typedef struct {
    char *name;
    char *value;
} attribute_t;

typedef struct {
    char *name;
    int num_attributes;
    attribute_t attributes[MAX_ELEMENTS];
} element_t;

typedef struct {
    int num_elements;
    element_t elements[MAX_ELEMENTS];
} xml_t;

void start_element(xml_t *xml, char *name) {
    element_t *element = &xml->elements[xml->num_elements];
    strcpy(element->name, name);
    element->num_attributes = 0;
}

void add_attribute(xml_t *xml, char *name, char *value) {
    element_t *element = &xml->elements[xml->num_elements - 1];
    attribute_t *attr = &element->attributes[element->num_attributes];
    strcpy(attr->name, name);
    strcpy(attr->value, value);
    element->num_attributes++;
}

void end_element(xml_t *xml) {
    xml->num_elements++;
}

void start_document(xml_t *xml) {
    xml->num_elements = 0;
}

void end_document(xml_t *xml) {
    // Do nothing
}

int main() {
    xml_t xml;
    start_document(&xml);

    char buffer[MAX_VALUE_LENGTH];
    while (fgets(buffer, MAX_VALUE_LENGTH, stdin)!= NULL) {
        char *line = strtok(buffer, "\n");
        while (line!= NULL) {
            if (strncmp(line, "<", 1) == 0) {
                char *name = strtok(line + 1, " ");
                start_element(&xml, name);
            } else if (strncmp(line, "/>", 2) == 0) {
                end_element(&xml);
            } else if (strncmp(line, "</", 2) == 0) {
                char *name = strtok(line + 2, " ");
                end_element(&xml);
            } else if (strncmp(line, "=", 1) == 0) {
                char *name = strtok(line + 1, " ");
                char *value = strtok(NULL, " ");
                add_attribute(&xml, name, value);
            }
            line = strtok(NULL, "\n");
        }
    }

    end_document(&xml);

    return 0;
}