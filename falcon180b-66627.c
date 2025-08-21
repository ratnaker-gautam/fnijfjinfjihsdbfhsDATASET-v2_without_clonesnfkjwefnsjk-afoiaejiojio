//Falcon-180B DATASET v1.0 Category: Building a XML Parser ; Style: portable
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
    int num_elements;
    element_t elements[MAX_ELEMENTS];
} xml_t;

xml_t* parse_xml(char* xml_string) {
    xml_t* xml = malloc(sizeof(xml_t));
    if (xml == NULL) {
        printf("Error: Could not allocate memory for XML parser.\n");
        exit(1);
    }

    char* current_element = strtok(xml_string, "<");
    int num_elements = 0;

    while (current_element!= NULL) {
        element_t new_element;
        strcpy(new_element.name, current_element);
        new_element.value[0] = '\0';
        current_element = strtok(NULL, ">");
        if (current_element == NULL) {
            printf("Error: Invalid XML format.\n");
            exit(1);
        }
        strcat(new_element.value, current_element);
        xml->elements[num_elements] = new_element;
        num_elements++;

        current_element = strtok(NULL, "<");
    }

    xml->num_elements = num_elements;
    return xml;
}

void print_xml(xml_t* xml) {
    printf("XML:\n");
    for (int i = 0; i < xml->num_elements; i++) {
        printf("Name: %s\nValue: %s\n", xml->elements[i].name, xml->elements[i].value);
    }
}

int main() {
    char* xml_string = "<name>John</name><age>30</age><city>New York</city>";
    xml_t* xml = parse_xml(xml_string);
    print_xml(xml);

    free(xml);
    return 0;
}