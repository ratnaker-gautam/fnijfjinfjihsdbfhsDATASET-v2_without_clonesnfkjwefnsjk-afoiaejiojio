//Falcon-180B DATASET v1.0 Category: Building a XML Parser ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ELEMENTS 100
#define MAX_NAME_LENGTH 100
#define MAX_VALUE_LENGTH 1000

typedef struct {
    char name[MAX_NAME_LENGTH];
    char value[MAX_VALUE_LENGTH];
} element;

typedef struct {
    int num_elements;
    element elements[MAX_ELEMENTS];
} xml_document;

xml_document* parse_xml(char* xml_text) {
    xml_document* doc = malloc(sizeof(xml_document));
    if (doc == NULL) {
        printf("Error: Could not allocate memory for XML document.\n");
        exit(1);
    }

    int num_elements = 0;
    char* current_element = strtok(xml_text, "<");
    while (current_element!= NULL) {
        if (num_elements >= MAX_ELEMENTS) {
            printf("Error: XML document contains too many elements.\n");
            exit(1);
        }

        element* elem = &doc->elements[num_elements];
        strncpy(elem->name, current_element, MAX_NAME_LENGTH);
        elem->name[MAX_NAME_LENGTH - 1] = '\0';

        char* value_start = strchr(current_element, '>');
        if (value_start == NULL) {
            printf("Error: Element does not have a closing '>' tag.\n");
            exit(1);
        }
        ++value_start;

        char* value_end = strchr(value_start, '<');
        if (value_end == NULL) {
            printf("Error: Element does not have a closing '<' tag.\n");
            exit(1);
        }
        *value_end = '\0';

        strncpy(elem->value, value_start, MAX_VALUE_LENGTH);
        elem->value[MAX_VALUE_LENGTH - 1] = '\0';

        ++num_elements;

        current_element = strtok(NULL, "<");
    }

    doc->num_elements = num_elements;

    return doc;
}

void print_xml_document(xml_document* doc) {
    printf("XML Document:\n");
    for (int i = 0; i < doc->num_elements; ++i) {
        element* elem = &doc->elements[i];
        printf("  %s: %s\n", elem->name, elem->value);
    }
}

int main() {
    char xml_text[] = "<name>John</name><age>30</age><city>New York</city>";
    xml_document* doc = parse_xml(xml_text);
    print_xml_document(doc);

    free(doc);
    return 0;
}