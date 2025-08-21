//Falcon-180B DATASET v1.0 Category: Building a XML Parser ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ELEMENTS 100
#define MAX_NAME_LEN 50
#define MAX_VALUE_LEN 200

// Define the structure of an XML element
typedef struct {
    char name[MAX_NAME_LEN];
    char value[MAX_VALUE_LEN];
} XMLElement;

// Define the structure of an XML document
typedef struct {
    int numElements;
    XMLElement elements[MAX_ELEMENTS];
} XMLDocument;

// Function to initialize an XML document
void initXMLDocument(XMLDocument* doc) {
    doc->numElements = 0;
}

// Function to add an element to the XML document
void addXMLElement(XMLDocument* doc, char* name, char* value) {
    if (doc->numElements >= MAX_ELEMENTS) {
        printf("Error: Maximum number of elements reached.\n");
        return;
    }

    strncpy(doc->elements[doc->numElements].name, name, MAX_NAME_LEN);
    strncpy(doc->elements[doc->numElements].value, value, MAX_VALUE_LEN);

    doc->numElements++;
}

// Function to print the XML document
void printXMLDocument(XMLDocument* doc) {
    for (int i = 0; i < doc->numElements; i++) {
        printf("<%s>%s</%s>\n", doc->elements[i].name, doc->elements[i].value, doc->elements[i].name);
    }
}

// Function to parse an XML string and populate the XML document
void parseXMLString(XMLDocument* doc, char* xmlString) {
    char* token = strtok(xmlString, "<");
    while (token!= NULL) {
        char* equalSign = strchr(token, '=');
        if (equalSign!= NULL) {
            *equalSign = '\0';
            addXMLElement(doc, token, equalSign + 1);
        } else {
            addXMLElement(doc, token, "");
        }

        token = strtok(NULL, "<");
    }
}

int main() {
    XMLDocument doc;
    initXMLDocument(&doc);

    char xmlString[] = "<name>John</name><age>30</age><city>New York</city>";
    parseXMLString(&doc, xmlString);
    printXMLDocument(&doc);

    return 0;
}