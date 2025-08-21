//Falcon-180B DATASET v1.0 Category: Building a XML Parser ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ELEMENTS 100
#define MAX_NAME_LENGTH 50
#define MAX_VALUE_LENGTH 200

// Structure for holding element information
typedef struct {
    char name[MAX_NAME_LENGTH];
    char value[MAX_VALUE_LENGTH];
} Element;

// Function prototypes
void parseElement(char *buffer, Element *element);
void printElement(Element *element);

int main(int argc, char *argv[]) {
    FILE *file;
    char buffer[MAX_ELEMENTS];
    Element element;

    // Open the XML file for reading
    file = fopen("example.xml", "r");

    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    // Parse the XML file
    while (fgets(buffer, MAX_ELEMENTS, file)!= NULL) {
        parseElement(buffer, &element);
        printElement(&element);
    }

    // Close the XML file
    fclose(file);

    return 0;
}

// Parses an XML element and stores its information in the given structure
void parseElement(char *buffer, Element *element) {
    char *nameStart = buffer;
    char *valueStart = NULL;
    int nameLength = 0;
    int valueLength = 0;

    // Find the start and end of the element name
    while (isspace(*(buffer + nameLength))) {
        nameLength++;
    }
    while (!isspace(*(buffer + nameLength))) {
        nameLength++;
    }

    // Copy the element name into the structure
    strncpy(element->name, nameStart, MAX_NAME_LENGTH - 1);
    element->name[MAX_NAME_LENGTH - 1] = '\0';

    // Find the start and end of the element value
    while (isspace(*(buffer + nameLength + 1))) {
        valueLength++;
    }
    while (!isspace(*(buffer + nameLength + valueLength))) {
        valueLength++;
    }

    // Copy the element value into the structure
    strncpy(element->value, buffer + nameLength + 1, MAX_VALUE_LENGTH - 1);
    element->value[MAX_VALUE_LENGTH - 1] = '\0';
}

// Prints the information for a given XML element
void printElement(Element *element) {
    printf("Name: %s\n", element->name);
    printf("Value: %s\n", element->value);
}