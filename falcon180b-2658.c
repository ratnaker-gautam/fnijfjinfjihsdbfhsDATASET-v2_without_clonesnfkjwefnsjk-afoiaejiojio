//Falcon-180B DATASET v1.0 Category: Building a XML Parser ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ELEMENTS 1000
#define MAX_NAME_LENGTH 100
#define MAX_VALUE_LENGTH 200

typedef struct element_s {
    char name[MAX_NAME_LENGTH];
    char value[MAX_VALUE_LENGTH];
} element_t;

typedef struct {
    int num_elements;
    element_t elements[MAX_ELEMENTS];
} xml_document_t;

xml_document_t* xml_parse(char* xml_string) {
    xml_document_t* document = (xml_document_t*)malloc(sizeof(xml_document_t));
    if (document == NULL) {
        printf("Error: Unable to allocate memory for XML document.\n");
        exit(1);
    }

    document->num_elements = 0;

    char* current_element = strtok(xml_string, "<");
    while (current_element!= NULL) {
        if (document->num_elements >= MAX_ELEMENTS) {
            printf("Error: XML document contains too many elements.\n");
            exit(1);
        }

        element_t* element = &document->elements[document->num_elements];
        strcpy(element->name, current_element);
        current_element = strtok(NULL, ">");
        if (current_element == NULL) {
            printf("Error: Invalid XML syntax.\n");
            exit(1);
        }

        current_element = strtok(current_element, "<");
        if (current_element == NULL) {
            printf("Error: Invalid XML syntax.\n");
            exit(1);
        }

        strcpy(element->value, current_element);
        document->num_elements++;

        current_element = strtok(NULL, ">");
        if (current_element == NULL) {
            printf("Error: Invalid XML syntax.\n");
            exit(1);
        }
    }

    return document;
}

void xml_print(xml_document_t* document) {
    for (int i = 0; i < document->num_elements; i++) {
        printf("<%s>%s</%s>\n", document->elements[i].name, document->elements[i].value, document->elements[i].name);
    }
}

int main() {
    char* xml_string = "<name>Sherlock Holmes</name><profession>Detective</profession><address>221B Baker Street</address>";
    xml_document_t* document = xml_parse(xml_string);
    xml_print(document);

    return 0;
}