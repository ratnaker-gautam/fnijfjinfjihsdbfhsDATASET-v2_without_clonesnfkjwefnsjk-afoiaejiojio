//GEMINI-pro DATASET v1.0 Category: Building a XML Parser ; Style: Cryptic
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *name;
    char *value;
} XMLAttribute;

typedef struct {
    char *name;
    XMLAttribute *attributes;
    size_t attributeCount;
    char *content;
} XMLElement;

typedef struct {
    XMLElement *rootElement;
} XMLDocument;

XMLDocument *XMLDocument_create() {
    XMLDocument *document = malloc(sizeof(XMLDocument));
    document->rootElement = NULL;
    return document;
}

void XMLDocument_destroy(XMLDocument *document) {
    if (document->rootElement != NULL) {
        XMLElement_destroy(document->rootElement);
    }
    free(document);
}

XMLElement *XMLElement_create(char *name) {
    XMLElement *element = malloc(sizeof(XMLElement));
    element->name = name;
    element->attributes = NULL;
    element->attributeCount = 0;
    element->content = NULL;
    return element;
}

void XMLElement_destroy(XMLElement *element) {
    if (element->attributes != NULL) {
        for (size_t i = 0; i < element->attributeCount; i++) {
            free(element->attributes[i].name);
            free(element->attributes[i].value);
        }
        free(element->attributes);
    }
    free(element->name);
    free(element->content);
    free(element);
}

void XMLElement_addAttribute(XMLElement *element, char *name, char *value) {
    element->attributes = realloc(element->attributes, (element->attributeCount + 1) * sizeof(XMLAttribute));
    element->attributes[element->attributeCount].name = name;
    element->attributes[element->attributeCount].value = value;
    element->attributeCount++;
}

void XMLElement_setContent(XMLElement *element, char *content) {
    element->content = content;
}

char *XMLDocument_toString(XMLDocument *document) {
    char *buffer = malloc(1024);
    size_t bufferSize = 1024;
    size_t bufferUsed = 0;

    void printElement(XMLElement *element) {
        bufferUsed += snprintf(buffer + bufferUsed, bufferSize - bufferUsed, "<%s", element->name);
        for (size_t i = 0; i < element->attributeCount; i++) {
            bufferUsed += snprintf(buffer + bufferUsed, bufferSize - bufferUsed, " %s=\"%s\"", element->attributes[i].name, element->attributes[i].value);
        }
        if (element->content == NULL) {
            bufferUsed += snprintf(buffer + bufferUsed, bufferSize - bufferUsed, " />");
        } else {
            bufferUsed += snprintf(buffer + bufferUsed, bufferSize - bufferUsed, ">%s</%s>", element->content, element->name);
        }
    }

    printElement(document->rootElement);

    return buffer;
}

int main() {
    XMLDocument *document = XMLDocument_create();
    XMLElement *rootElement = XMLElement_create("root");
    XMLElement_addAttribute(rootElement, "id", "1");
    XMLElement_setContent(rootElement, "Hello, world!");
    document->rootElement = rootElement;

    char *xmlString = XMLDocument_toString(document);
    printf("%s\n", xmlString);

    XMLDocument_destroy(document);
    free(xmlString);

    return 0;
}