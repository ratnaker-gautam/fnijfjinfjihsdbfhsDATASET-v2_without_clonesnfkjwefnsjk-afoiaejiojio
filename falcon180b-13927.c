//Falcon-180B DATASET v1.0 Category: Building a XML Parser ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ELEMENTS 1000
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

    char* current_element = strtok(xml_string, "<");
    while (current_element!= NULL) {
        element_t* element = &(xml->elements[xml->num_elements]);
        strcpy(element->name, current_element);
        current_element = strtok(NULL, ">");
        if (current_element!= NULL) {
            strcpy(element->value, current_element);
        } else {
            element->value[0] = '\0';
        }
        xml->num_elements++;
        current_element = strtok(NULL, "<");
    }

    return xml;
}

void print_xml(xml_t* xml) {
    for (int i = 0; i < xml->num_elements; i++) {
        element_t* element = &(xml->elements[i]);
        printf("%s: %s\n", element->name, element->value);
    }
}

int main() {
    char* xml_string = "<name>John</name><age>30</age><city>New York</city>";
    xml_t* xml = parse_xml(xml_string);
    print_xml(xml);

    free(xml);
    return 0;
}