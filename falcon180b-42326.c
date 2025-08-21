//Falcon-180B DATASET v1.0 Category: Building a XML Parser ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ELEMENTS 100
#define MAX_NAME_LEN 50
#define MAX_VALUE_LEN 200

typedef struct element {
    char name[MAX_NAME_LEN];
    char value[MAX_VALUE_LEN];
} Element;

Element elements[MAX_ELEMENTS];
int num_elements = 0;

void startElement(const char* name) {
    Element* element = &elements[num_elements];
    strcpy(element->name, name);
    num_elements++;
}

void endElement() {
    num_elements--;
}

void characters(const char* value) {
    Element* element = &elements[num_elements - 1];
    strcpy(element->value, value);
}

void parse(const char* xml) {
    int i = 0;
    char* buffer = (char*) malloc(MAX_VALUE_LEN);
    char* token;

    while ((token = strtok(xml, "<"))!= NULL) {
        if (i == 0) {
            startElement(token);
        } else {
            endElement();
        }
        i++;
    }

    while ((token = strtok(NULL, ">"))!= NULL) {
        if (i > 0 && i <= num_elements) {
            characters(token);
        }
        i++;
    }

    free(buffer);
}

void printElements() {
    for (int i = 0; i < num_elements; i++) {
        printf("Name: %s\nValue: %s\n\n", elements[i].name, elements[i].value);
    }
}

int main() {
    const char* xml = "<root><element1>Value1</element1><element2>Value2</element2></root>";

    parse(xml);
    printElements();

    return 0;
}