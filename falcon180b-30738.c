//Falcon-180B DATASET v1.0 Category: Building a XML Parser ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ELEMENT_SIZE 1000

// Define the structure of the XML element
typedef struct {
    char name[MAX_ELEMENT_SIZE];
    char value[MAX_ELEMENT_SIZE];
    struct xmlElement *next;
} xmlElement;

// Define the XML parser
typedef struct {
    xmlElement *root;
} xmlParser;

// Function to create a new XML element
xmlElement *createElement(char *name, char *value) {
    xmlElement *element = (xmlElement *)malloc(sizeof(xmlElement));
    strcpy(element->name, name);
    strcpy(element->value, value);
    element->next = NULL;
    return element;
}

// Function to add an XML element to the parser
void addElement(xmlParser *parser, xmlElement *element) {
    if (parser->root == NULL) {
        parser->root = element;
    } else {
        xmlElement *current = parser->root;
        while (current->next!= NULL) {
            current = current->next;
        }
        current->next = element;
    }
}

// Function to parse an XML document
void parseXML(char *xml, xmlParser *parser) {
    char *token = strtok(xml, "<");
    while (token!= NULL) {
        char *elementName = strtok(NULL, " ");
        char *elementValue = strtok(NULL, ">");
        if (elementName!= NULL && elementValue!= NULL) {
            xmlElement *newElement = createElement(elementName, elementValue);
            addElement(parser, newElement);
        }
        token = strtok(NULL, "<");
    }
}

// Function to print the XML elements
void printElements(xmlElement *element) {
    while (element!= NULL) {
        printf("Name: %s\nValue: %s\n", element->name, element->value);
        element = element->next;
    }
}

// Main function
int main() {
    char xml[] = "<root><element1 value=\"value1\"><element2 value=\"value2\"></element2></root>";
    xmlParser parser;
    parser.root = NULL;
    parseXML(xml, &parser);
    printElements(parser.root);
    return 0;
}