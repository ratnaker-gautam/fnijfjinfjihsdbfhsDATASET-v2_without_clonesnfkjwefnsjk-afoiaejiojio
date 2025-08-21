//Falcon-180B DATASET v1.0 Category: Building a XML Parser ; Style: surprised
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

xml_t* parse_xml(char* xml_string) {
    xml_t* xml = (xml_t*) malloc(sizeof(xml_t));
    if (xml == NULL) {
        printf("Error: could not allocate memory for XML structure.\n");
        return NULL;
    }

    xml->num_elements = 0;

    char* current_element = strtok(xml_string, "<");
    while (current_element!= NULL) {
        element_t* element = &(xml->elements[xml->num_elements]);
        strncpy(element->name, current_element, MAX_NAME_LENGTH);
        element->name[MAX_NAME_LENGTH - 1] = '\0';

        current_element = strtok(NULL, ">");
        if (current_element == NULL) {
            printf("Error: missing closing angle bracket for element.\n");
            free(xml);
            return NULL;
        }

        current_element = strtok(NULL, "<");
        if (current_element == NULL) {
            printf("Error: missing opening angle bracket for element.\n");
            free(xml);
            return NULL;
        }

        strncpy(element->value, current_element, MAX_VALUE_LENGTH);
        element->value[MAX_VALUE_LENGTH - 1] = '\0';

        xml->num_elements++;
    }

    return xml;
}

void print_xml(xml_t* xml) {
    for (int i = 0; i < xml->num_elements; i++) {
        element_t* element = &(xml->elements[i]);
        printf("<%s>%s</%s>\n", element->name, element->value, element->name);
    }
}

int main() {
    char* xml_string = "<name>John</name><age>30</age><gender>Male</gender>";
    xml_t* xml = parse_xml(xml_string);
    if (xml!= NULL) {
        print_xml(xml);
        free(xml);
    }

    return 0;
}