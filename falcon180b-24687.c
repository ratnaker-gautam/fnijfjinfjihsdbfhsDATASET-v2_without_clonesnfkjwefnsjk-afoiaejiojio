//Falcon-180B DATASET v1.0 Category: Building a XML Parser ; Style: Cyberpunk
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
    xml_t* result = malloc(sizeof(xml_t));
    if (result == NULL) {
        printf("Error: Memory allocation failed.\n");
        exit(1);
    }

    result->num_elements = 0;

    char* current_element = strtok(xml_string, "<");
    while (current_element!= NULL) {
        if (result->num_elements >= MAX_ELEMENTS) {
            printf("Error: Maximum number of elements reached.\n");
            exit(1);
        }

        element_t* new_element = &result->elements[result->num_elements];
        strncpy(new_element->name, current_element, MAX_NAME_LENGTH);
        new_element->name[MAX_NAME_LENGTH - 1] = '\0';

        char* value_start = strstr(current_element, ">") + 1;
        strncpy(new_element->value, value_start, MAX_VALUE_LENGTH);
        new_element->value[MAX_VALUE_LENGTH - 1] = '\0';

        result->num_elements++;

        current_element = strtok(NULL, "<");
    }

    return result;
}

void print_xml(xml_t* xml) {
    for (int i = 0; i < xml->num_elements; i++) {
        printf("<%s>%s</%s>\n", xml->elements[i].name, xml->elements[i].value, xml->elements[i].name);
    }
}

int main() {
    char* xml_string = "<name>Neo</name><age>30</age><occupation>Hacker</occupation>";
    xml_t* xml = parse_xml(xml_string);
    print_xml(xml);

    free(xml);
    return 0;
}