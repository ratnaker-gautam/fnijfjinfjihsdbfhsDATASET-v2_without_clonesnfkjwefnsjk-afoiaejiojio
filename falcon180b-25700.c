//Falcon-180B DATASET v1.0 Category: Building a XML Parser ; Style: ephemeral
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

xml_t* parse_xml(char* xml_string) {
    xml_t* xml = malloc(sizeof(xml_t));
    if (xml == NULL) {
        printf("Error: could not allocate memory for XML parser.\n");
        return NULL;
    }

    xml->num_elements = 0;

    char* current_tag = strtok(xml_string, "<");
    while (current_tag!= NULL) {
        char* closing_tag = strtok(NULL, ">");
        if (closing_tag == NULL) {
            printf("Error: malformed XML string.\n");
            free(xml);
            return NULL;
        }

        char* element_name = strtok(current_tag, " ");
        char* element_value = strtok(NULL, " ");

        if (element_name == NULL || element_value == NULL) {
            printf("Error: malformed XML string.\n");
            free(xml);
            return NULL;
        }

        strncpy(xml->elements[xml->num_elements].name, element_name, MAX_NAME_LENGTH);
        strncpy(xml->elements[xml->num_elements].value, element_value, MAX_VALUE_LENGTH);

        xml->num_elements++;

        current_tag = strtok(NULL, "<");
    }

    return xml;
}

void print_xml(xml_t* xml) {
    for (int i = 0; i < xml->num_elements; i++) {
        printf("<%s>%s</%s>\n", xml->elements[i].name, xml->elements[i].value, xml->elements[i].name);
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