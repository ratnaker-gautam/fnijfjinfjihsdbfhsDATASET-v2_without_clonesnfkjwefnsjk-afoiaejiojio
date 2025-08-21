//GPT-4o-mini DATASET v1.0 Category: Building a XML Parser ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TAG_NAME 100
#define MAX_VALUE_LENGTH 256

typedef struct XmlNode {
    char tag[MAX_TAG_NAME];
    char value[MAX_VALUE_LENGTH];
    struct XmlNode *next;
} XmlNode;

XmlNode* createNode(const char* tag, const char* value) {
    XmlNode* newNode = (XmlNode*) malloc(sizeof(XmlNode));
    if (newNode == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    strncpy(newNode->tag, tag, MAX_TAG_NAME);
    strncpy(newNode->value, value, MAX_VALUE_LENGTH);
    newNode->next = NULL;
    return newNode;
}

void freeNode(XmlNode* node) {
    free(node);
}

void printXmlNode(XmlNode* node) {
    if (node != NULL) {
        printf("Tag: %s, Value: %s\n", node->tag, node->value);
    }
}

void parseXml(const char* xmlData) {
    const char* pos = xmlData;
    char tag[MAX_TAG_NAME], value[MAX_VALUE_LENGTH];
    
    while (*pos != '\0') {
        if (sscanf(pos, "<%99[^>]>", tag) == 1) {
            pos += strlen(tag) + 2;  // Skip the tag
            char* valueStart = strchr(pos, '<');
            if (valueStart != NULL) {
                size_t valueLen = valueStart - pos;
                strncpy(value, pos, valueLen);
                value[valueLen] = '\0';  // Null-terminate the value

                XmlNode* xmlNode = createNode(tag, value);
                printXmlNode(xmlNode);
                freeNode(xmlNode);

                pos = valueStart + 1; // Move past the closing tag
            }
        } else {
            pos++;
        }
    }
}

int main() {
    const char* sampleXml = "<greeting>Hello, World!</greeting><farewell>Goodbye!</farewell>";
    
    printf("Parsing the following XML data:\n%s\n\n", sampleXml);
    printf("Parsed XML nodes:\n");
    
    parseXml(sampleXml);

    return 0;
}