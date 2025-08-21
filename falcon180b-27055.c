//Falcon-180B DATASET v1.0 Category: Building a XML Parser ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ELEMENTS 1000

// Define the structure for the XML element
typedef struct {
    char* name;
    char* value;
    struct xml_element* next;
} xml_element;

// Function to create a new XML element
xml_element* create_element(char* name, char* value) {
    xml_element* new_element = (xml_element*) malloc(sizeof(xml_element));
    new_element->name = strdup(name);
    new_element->value = strdup(value);
    new_element->next = NULL;
    return new_element;
}

// Function to add a child element to a parent element
void add_child(xml_element* parent, xml_element* child) {
    child->next = parent->next;
    parent->next = child;
}

// Function to print the XML elements
void print_elements(xml_element* elements) {
    while (elements!= NULL) {
        printf("<%s>%s</%s>\n", elements->name, elements->value, elements->name);
        elements = elements->next;
    }
}

// Function to parse the XML string
void parse_xml(char* xml_string) {
    char* current_element = strtok(xml_string, "<");
    xml_element* root = NULL;
    xml_element* current = NULL;

    while (current_element!= NULL) {
        if (strcmp(current_element, "<") == 0) {
            // Found a new element
            char* element_name = strtok(NULL, " ");
            char* element_value = strtok(NULL, ">");

            // Create a new element and add it to the root
            xml_element* new_element = create_element(element_name, element_value);
            if (root == NULL) {
                root = new_element;
            } else {
                add_child(current, new_element);
            }

            current = new_element;
        } else if (strcmp(current_element, ">") == 0) {
            // Found the end of an element
            if (current!= NULL) {
                current = current->next;
            }
        } else {
            // Found the value of an element
            char* element_value = strtok(NULL, ">");
            if (current!= NULL) {
                current->value = strdup(element_value);
            }
        }

        current_element = strtok(NULL, "<");
    }

    // Print the XML elements
    print_elements(root);
}

int main() {
    char xml_string[] = "<root><element1>Value1</element1><element2>Value2</element2></root>";
    parse_xml(xml_string);

    return 0;
}