//GPT-4o-mini DATASET v1.0 Category: Building a XML Parser ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TAG_NAME 50
#define MAX_TAG_CONTENT 256

typedef struct Element {
    char tagName[MAX_TAG_NAME];
    char content[MAX_TAG_CONTENT];
    struct Element* next;
} Element;

// Function to create a new XML element
Element* createElement(const char* tagName, const char* content) {
    Element* newElement = (Element*)malloc(sizeof(Element));
    if (newElement == NULL) {
        perror("Unable to allocate memory for new Element");
        exit(EXIT_FAILURE);
    }
    strncpy(newElement->tagName, tagName, MAX_TAG_NAME);
    strncpy(newElement->content, content, MAX_TAG_CONTENT);
    newElement->next = NULL;
    return newElement;
}

// Function to parse XML content
Element* parseXML(const char* xmlInput) {
    Element* head = NULL;
    Element* tail = NULL;
    const char* ptr = xmlInput;

    while (*ptr != '\0') {
        if (*ptr == '<') {
            ptr++; // Move past '<'
            const char* startTag = ptr;

            while (*ptr != '>' && *ptr != '\0') {
                ptr++;
            }
            if (*ptr == '\0') break; // No closing tag found

            char tagName[MAX_TAG_NAME];
            size_t tagLength = ptr - startTag;
            strncpy(tagName, startTag, tagLength);
            tagName[tagLength] = '\0'; // Null terminate the tag name

            ptr++; // Move past '>'

            const char* startContent = ptr;
            while (*ptr != '<' && *ptr != '\0') {
                ptr++;
            }
            size_t contentLength = ptr - startContent;
            char content[MAX_TAG_CONTENT];
            strncpy(content, startContent, contentLength);
            content[contentLength] = '\0'; // Null terminate the content

            // Create a new element for this tag
            Element* newElement = createElement(tagName, content);

            // Link the element into the list
            if (head == NULL) {
                head = newElement;
                tail = newElement;
            } else {
                tail->next = newElement;
                tail = newElement;
            }
        } else {
            ptr++;
        }
    }
    return head;
}

// Function to print the parsed XML elements
void printParsedElements(Element* head) {
    printf("🎉 Parsed XML Elements 🎉\n");
    while (head != NULL) {
        printf("Tag: %s\n", head->tagName);
        printf("Content: %s\n\n", head->content);
        head = head->next;
    }
}

// Function to free the parsed elements
void freeParsedElements(Element* head) {
    while (head != NULL) {
        Element* temp = head;
        head = head->next;
        free(temp);
    }
}

// Main function to run the XML parser
int main() {
    const char* xmlData = "<greeting>Hello, world!</greeting><farewell>Goodbye, world!</farewell>";

    printf("🌟 Welcome to the Happy XML Parser! 🌟\n");
    printf("Parsing the following XML data:\n%s\n\n", xmlData);

    Element* parsedElements = parseXML(xmlData);
    printParsedElements(parsedElements);
    freeParsedElements(parsedElements);

    printf("🎉 All done! Happy coding! 🎉\n");
    return 0;
}