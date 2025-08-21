//Falcon-180B DATASET v1.0 Category: Building a XML Parser ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ELEMENTS 100
#define MAX_NAME_LEN 50
#define MAX_VALUE_LEN 200

// Define a structure for each element in the XML document
typedef struct {
    char name[MAX_NAME_LEN];
    char value[MAX_VALUE_LEN];
} xmlElement;

// Define a structure for the XML document
typedef struct {
    int numElements;
    xmlElement elements[MAX_ELEMENTS];
} xmlDocument;

// Function to initialize an XML element
void initElement(xmlElement* element) {
    strcpy(element->name, "");
    strcpy(element->value, "");
}

// Function to add an element to the XML document
void addElement(xmlDocument* doc, char* name, char* value) {
    if (doc->numElements >= MAX_ELEMENTS) {
        printf("Error: Maximum number of elements reached.\n");
        return;
    }

    xmlElement* newElement = &doc->elements[doc->numElements];
    initElement(newElement);

    strcpy(newElement->name, name);
    strcpy(newElement->value, value);

    doc->numElements++;
}

// Function to print the XML document
void printDocument(xmlDocument* doc) {
    printf("<document>\n");

    for (int i = 0; i < doc->numElements; i++) {
        xmlElement* element = &doc->elements[i];

        printf("  <%s>%s</%s>\n", element->name, element->value, element->name);
    }

    printf("</document>\n");
}

// Function to parse an XML string and populate the XML document
void parseXML(xmlDocument* doc, char* xmlString) {
    char* currentElement = strtok(xmlString, "<");

    while (currentElement!= NULL) {
        char* elementName = strtok(currentElement, ">");
        char* elementValue = strtok(NULL, ">");

        if (elementName == NULL || elementValue == NULL) {
            printf("Error: Invalid XML format.\n");
            return;
        }

        addElement(doc, elementName, elementValue);

        currentElement = strtok(NULL, "<");
    }
}

int main() {
    xmlDocument doc;
    initElement(&doc);

    addElement(&doc, "title", "My XML Document");
    addElement(&doc, "author", "John Doe");
    addElement(&doc, "date", "2022-01-01");

    printDocument(&doc);

    return 0;
}