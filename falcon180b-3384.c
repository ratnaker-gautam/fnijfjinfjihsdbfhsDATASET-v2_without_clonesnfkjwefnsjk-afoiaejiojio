//Falcon-180B DATASET v1.0 Category: Building a XML Parser ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ELEMENTS 100
#define MAX_NAME_LENGTH 50
#define MAX_VALUE_LENGTH 100

// Define the structure of an XML element
typedef struct {
    char name[MAX_NAME_LENGTH];
    char value[MAX_VALUE_LENGTH];
} XMLElement;

// Define the structure of an XML document
typedef struct {
    int numElements;
    XMLElement elements[MAX_ELEMENTS];
} XMLDocument;

// Function to initialize an XML document
void initXMLDocument(XMLDocument *doc) {
    doc->numElements = 0;
}

// Function to add an element to the XML document
void addElement(XMLDocument *doc, char *name, char *value) {
    if (doc->numElements >= MAX_ELEMENTS) {
        printf("Error: Maximum number of elements reached.\n");
        return;
    }

    strcpy(doc->elements[doc->numElements].name, name);
    strcpy(doc->elements[doc->numElements].value, value);

    doc->numElements++;
}

// Function to print the XML document
void printXMLDocument(XMLDocument *doc) {
    printf("<document>\n");

    for (int i = 0; i < doc->numElements; i++) {
        printf("<element name=\"%s\">%s</element>\n", doc->elements[i].name, doc->elements[i].value);
    }

    printf("</document>\n");
}

// Function to parse an XML string and populate the XML document
void parseXMLString(XMLDocument *doc, char *xmlString) {
    char *token = strtok(xmlString, "<");
    while (token!= NULL) {
        XMLElement element;
        strcpy(element.name, token);
        token = strtok(NULL, ">");
        if (token == NULL) {
            printf("Error: Malformed XML.\n");
            return;
        }

        token = strtok(NULL, "<");
        if (token == NULL) {
            printf("Error: Malformed XML.\n");
            return;
        }

        strcpy(element.value, token);
        addElement(doc, element.name, element.value);

        token = strtok(NULL, ">");
        if (token == NULL) {
            printf("Error: Malformed XML.\n");
            return;
        }
    }
}

int main() {
    XMLDocument doc;
    initXMLDocument(&doc);

    char xmlString[] = "<document><element name=\"Sherlock Holmes\">Detective</element><element name=\"Dr. Watson\">Sidekick</element></document>";
    parseXMLString(&doc, xmlString);
    printXMLDocument(&doc);

    return 0;
}