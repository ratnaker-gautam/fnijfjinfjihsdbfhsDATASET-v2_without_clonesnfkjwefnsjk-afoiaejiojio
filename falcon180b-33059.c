//Falcon-180B DATASET v1.0 Category: Building a XML Parser ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ELEMENTS 100
#define MAX_NAME_LEN 50
#define MAX_VALUE_LEN 100

typedef struct {
    char name[MAX_NAME_LEN];
    char value[MAX_VALUE_LEN];
} element_t;

typedef struct {
    int num_elements;
    element_t elements[MAX_ELEMENTS];
} xml_t;

xml_t* parse_xml(char* xml_data) {
    xml_t* xml = malloc(sizeof(xml_t));
    if (xml == NULL) {
        printf("Error: Memory allocation failed.\n");
        return NULL;
    }

    char* token = strtok(xml_data, "<");
    while (token!= NULL) {
        if (xml->num_elements >= MAX_ELEMENTS) {
            printf("Error: Maximum number of elements exceeded.\n");
            free(xml);
            return NULL;
        }

        element_t* element = &(xml->elements[xml->num_elements]);
        strcpy(element->name, token);

        token = strtok(NULL, ">");
        if (token == NULL) {
            printf("Error: Invalid XML data.\n");
            free(xml);
            return NULL;
        }

        if (strcmp(token, "") == 0) {
            strcpy(element->value, "");
        } else {
            strcpy(element->value, token);
        }

        xml->num_elements++;

        token = strtok(NULL, "<");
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
    char* xml_data = "<name>John</name><age>30</age><city>New York</city>";
    xml_t* xml = parse_xml(xml_data);

    if (xml!= NULL) {
        print_xml(xml);
        free(xml);
    }

    return 0;
}