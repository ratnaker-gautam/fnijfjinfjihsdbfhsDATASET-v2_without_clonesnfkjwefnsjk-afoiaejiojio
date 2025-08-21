//Falcon-180B DATASET v1.0 Category: Building a XML Parser ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ELEMENTS 100
#define MAX_NAME_LENGTH 50
#define MAX_VALUE_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    char value[MAX_VALUE_LENGTH];
} element_t;

typedef struct {
    int num_elements;
    element_t elements[MAX_ELEMENTS];
} xml_t;

xml_t* parse_xml(char* xml_string) {
    xml_t* xml = malloc(sizeof(xml_t));
    if (xml == NULL) {
        printf("Error: Failed to allocate memory for XML object.\n");
        return NULL;
    }

    char* token = strtok(xml_string, "<");
    while (token!= NULL) {
        element_t* element = malloc(sizeof(element_t));
        if (element == NULL) {
            printf("Error: Failed to allocate memory for element object.\n");
            free(xml);
            return NULL;
        }

        strcpy(element->name, token);
        token = strtok(NULL, ">");
        if (token == NULL) {
            printf("Error: Malformed XML.\n");
            free(element);
            free(xml);
            return NULL;
        }

        strcpy(element->value, token);
        xml->elements[xml->num_elements++] = *element;
        free(element);

        token = strtok(NULL, "<");
    }

    return xml;
}

void print_xml(xml_t* xml) {
    for (int i = 0; i < xml->num_elements; i++) {
        printf("%s: %s\n", xml->elements[i].name, xml->elements[i].value);
    }
}

int main() {
    char* xml_string = "<name>John</name><age>30</age>";
    xml_t* xml = parse_xml(xml_string);

    if (xml!= NULL) {
        print_xml(xml);
        free(xml);
    }

    return 0;
}