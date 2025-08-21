//GPT-4o-mini DATASET v1.0 Category: Building a XML Parser ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TAG_NAME 64
#define MAX_XML_LEN 1024

typedef struct Element {
    char tagName[MAX_TAG_NAME];
    char *content;
    struct Element *next;
    struct Element *children;
} Element;

// Function to create a new XML element
Element* createElement(const char *tagName) {
    Element *newElement = (Element *)malloc(sizeof(Element));
    if (newElement) {
        strcpy(newElement->tagName, tagName);
        newElement->content = NULL;
        newElement->next = NULL;
        newElement->children = NULL;
    }
    return newElement;
}

// Function to parse XML string
Element* parseXML(const char *xml) {
    Element *head = NULL;
    Element *current = NULL;
    char tag[MAX_TAG_NAME];
    char *contentStart = NULL;
    int len = strlen(xml);
    int i = 0;

    while (i < len) {
        if (xml[i] == '<') {
            // Check for closing tag
            if (xml[i + 1] == '/') {
                // Move to next character to skip "/"
                i += 2;
                while (xml[i] != '>' && xml[i] != '\0') {
                    i++;
                }
            } else {
                // Read the tag name
                int tagIndex = 0;
                i++;
                while (xml[i] != '>' && xml[i] != ' ' && xml[i] != '\0') {
                    if (tagIndex < MAX_TAG_NAME - 1) {
                        tag[tagIndex++] = xml[i];
                        tagIndex++;
                    }
                    i++;
                }
                tag[tagIndex] = '\0';

                // Create new element
                Element *newElement = createElement(tag);
                if (!head) {
                    head = newElement;
                }
                if (current) {
                    if (current->children == NULL) {
                        current->children = newElement;
                    } else {
                        Element *temp = current->children;
                        while (temp->next) {
                            temp = temp->next;
                        }
                        temp->next = newElement;
                    }
                }
                current = newElement;

                // Skip whitespace
                while (xml[i] == ' ' && xml[i] != '>') {
                    i++;
                }
                if (xml[i] == '>') {
                    i++;
                }

                // Handle content within tags
                if (xml[i] != '<' && xml[i] != '\0') {
                    contentStart = (char *)&xml[i];
                    while (xml[i] != '<' && xml[i] != '\0') {
                        i++;
                    }
                    // Allocate and fill content
                    size_t contentLength = &xml[i] - contentStart;
                    current->content = (char *)malloc(contentLength + 1);
                    strncpy(current->content, contentStart, contentLength);
                    current->content[contentLength] = '\0';
                }
            }
        } else {
            i++;
        }
    }
    return head;
}

// Function to print XML elements recursively
void printElements(Element *element, int indent) {
    if (!element) return;

    for (int i = 0; i < indent; i++) {
        printf("  ");
    }
    printf("<%s>", element->tagName);
    if (element->content) {
        printf("%s", element->content);
    }
    printf("\n");

    if (element->children) {
        printElements(element->children, indent + 1);
    }

    if (element->next) {
        printElements(element->next, indent);
    }
}

// Clean up allocated memory
void freeElements(Element *element) {
    if (!element) return;

    if (element->children) {
        freeElements(element->children);
    }
    if (element->content) {
        free(element->content);
    }
    freeElements(element->next);
    free(element);
}

int main() {
    const char *xml = "<root><child1>Hello</child1><child2><subchild>World</subchild></child2></root>";

    Element *parsedXML = parseXML(xml);
    printElements(parsedXML, 0);
    freeElements(parsedXML);

    return 0;
}