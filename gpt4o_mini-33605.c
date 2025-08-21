//GPT-4o-mini DATASET v1.0 Category: Building a XML Parser ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER 1024

// Structure to hold the XML element
typedef struct XmlElement {
    char tag[MAX_BUFFER];
    char value[MAX_BUFFER];
    struct XmlElement *next;
    struct XmlElement *parent;
} XmlElement;

// Function to create a new XML element
XmlElement *createElement(const char *tag, const char *value) {
    XmlElement *elem = (XmlElement *)malloc(sizeof(XmlElement));
    if (elem) {
        strncpy(elem->tag, tag, MAX_BUFFER);
        strncpy(elem->value, value, MAX_BUFFER);
        elem->next = NULL;
        elem->parent = NULL;
    }
    return elem;
}

// Function to parse XML content
XmlElement *parseXml(const char *xml) {
    XmlElement *head = NULL;
    XmlElement *current = NULL;

    const char *start = xml;
    char tag[MAX_BUFFER];
    char value[MAX_BUFFER];

    while (*start) {
        // Look for opening tag
        if (*start == '<') {
            const char *endTag = strchr(start, '>');
            if (endTag) {
                size_t tagLength = endTag - start - 1;
                strncpy(tag, start + 1, tagLength);
                tag[tagLength] = '\0'; // Null-terminate the tag string
                
                // Initialize the value as empty
                value[0] = '\0';
                
                // Move pointer past the end of the tag
                start = endTag + 1;

                // Look for the corresponding closing tag
                const char *closingTag = strstr(start, tag);
                if (closingTag) {
                    const char *endClosingTag = strchr(closingTag, '>');
                    if (endClosingTag) {
                        size_t valueLength = closingTag - start;
                        strncpy(value, start, valueLength);
                        value[valueLength] = '\0'; // Null-terminate the value string
                        
                        // Create the new XmlElement
                        XmlElement *newElem = createElement(tag, value);
                        
                        // Link the new element into the list
                        if (!head) {
                            head = newElem;
                        } else {
                            current->next = newElem;
                        }
                        current = newElem;

                        // Move the start pointer past the closing tag
                        start = endClosingTag + 1;
                    }
                } else {
                    break; // No closing tag found, error in XML
                }
            }
        } else {
            start++;
        }
    }
    return head;
}

// Function to print XML elements
void printXmlElements(XmlElement *elem) {
    while (elem) {
        printf("Tag: %s\nValue: %s\n", elem->tag, elem->value);
        elem = elem->next;
    }
}

// Function to free the XML elements
void freeXmlElements(XmlElement *elem) {
    while (elem) {
        XmlElement *temp = elem;
        elem = elem->next;
        free(temp);
    }
}

int main() {
    const char *xmlData = "<greeting>Hello</greeting><subject>World</subject><exclamation>!</exclamation>";

    printf("Parsing XML data...\n");

    XmlElement *parsedElements = parseXml(xmlData);

    printf("Parsed XML elements:\n");
    printXmlElements(parsedElements);

    // Free the allocated memory for parsed XML elements
    freeXmlElements(parsedElements);

    printf("Finished processing XML data!\n");

    return 0;
}