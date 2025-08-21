//GPT-4o-mini DATASET v1.0 Category: Building a XML Parser ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ELEMENT 256
#define MAX_VALUE 1024

typedef struct Node {
    char element[MAX_ELEMENT];
    char value[MAX_VALUE];
    struct Node* next;
} Node;

Node* createNode(const char* element, const char* value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    if (!newNode) {
        perror("Failed to allocate memory for new node");
        exit(EXIT_FAILURE);
    }
    strncpy(newNode->element, element, MAX_ELEMENT);
    strncpy(newNode->value, value, MAX_VALUE);
    newNode->next = NULL;
    return newNode;
}

typedef struct {
    Node* head;
} XMLParser;

void initParser(XMLParser* parser) {
    parser->head = NULL;
}

void appendNode(XMLParser* parser, const char* element, const char* value) {
    Node* newNode = createNode(element, value);
    newNode->next = parser->head;
    parser->head = newNode;
}

void freeParser(XMLParser* parser) {
    Node* current = parser->head;
    Node* nextNode;

    while (current != NULL) {
        nextNode = current->next;
        free(current);
        current = nextNode;
    }
}

void printParsedData(const XMLParser* parser) {
    Node* current = parser->head;
    while (current != NULL) {
        printf("Element: %s, Value: %s\n", current->element, current->value);
        current = current->next;
    }
}

char* trimWhitespace(char* str) {
    char* end;

    while (*str == ' ') str++;

    if (*str == 0) return str;

    end = str + strlen(str) - 1;
    while (end > str && *end == ' ') end--;

    *(end + 1) = 0;

    return str;
}

void parseXML(XMLParser* parser, const char* xmlContent) {
    char* pos = (char*)xmlContent;
    char element[MAX_ELEMENT];
    char value[MAX_VALUE];

    while (*pos) {
        if (*pos == '<') {
            char* endTag = strchr(pos, '>');
            if (endTag) {
                size_t elemLen = endTag - pos - 1;
                strncpy(element, pos + 1, elemLen);
                element[elemLen] = '\0';

                pos = endTag + 1; // Move past the closing '>'

                // Get the value until the next opening tag
                char* valueStart = strstr(pos, "<");
                size_t valueLen;

                if (valueStart) {
                    valueLen = valueStart - pos; // Length of the value
                    strncpy(value, pos, valueLen);
                    value[valueLen] = '\0';
                    pos = valueStart; // Move past the opening tag
                }

                // Trim whitespace from element and value
                appendNode(parser, trimWhitespace(element), trimWhitespace(value));
            }
        } else {
            pos++;
        }
    }
}

int main() {
    XMLParser parser;
    initParser(&parser);

    const char* xmlData = 
        "<root>\n"
        "   <item>Value 1</item>\n"
        "   <item>Value 2</item>\n"
        "   <item>\n"
        "      Value 3\n"
        "   </item>\n"
        "</root>\n";

    // Parse the XML data
    parseXML(&parser, xmlData);

    // Print parsed data
    printf("Parsed XML Data:\n");
    printParsedData(&parser);

    // Cleanup
    freeParser(&parser);
    return 0;
}