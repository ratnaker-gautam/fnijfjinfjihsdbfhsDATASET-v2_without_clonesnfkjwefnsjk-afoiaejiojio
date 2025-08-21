//GPT-4o-mini DATASET v1.0 Category: Building a XML Parser ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TAG_NAME 256
#define MAX_TAG_VALUE 1024

typedef struct XmlNode {
    char tagName[MAX_TAG_NAME];
    char tagValue[MAX_TAG_VALUE];
    struct XmlNode** children;
    int childCount;
} XmlNode;

// Function to create a new XML node
XmlNode* createNode(const char* tagName) {
    XmlNode* newNode = (XmlNode*)malloc(sizeof(XmlNode));
    strcpy(newNode->tagName, tagName);
    strcpy(newNode->tagValue, "");
    newNode->children = NULL;
    newNode->childCount = 0;
    return newNode;
}

// Function to add a child to the XML node
void addChild(XmlNode* parent, XmlNode* child) {
    parent->children = realloc(parent->children, sizeof(XmlNode*) * (parent->childCount + 1));
    parent->children[parent->childCount] = child;
    parent->childCount++;
}

// Function to parse the XML string recursively
XmlNode* parseXML(const char** xmlStr, int* index) {
    XmlNode* currentNode = NULL;

    while (xmlStr[*index] != NULL) {
        if (strncmp(xmlStr[*index], "<", 1) == 0) {
            if (strncmp(xmlStr[*index], "</", 2) == 0) { // End tag
                (*index)++;
                return currentNode; // Return to parent
            } else { // Start tag
                char tagName[MAX_TAG_NAME];
                sscanf(xmlStr[*index], "<%[^>]", tagName); // Extract the tag name
                currentNode = createNode(tagName);
                (*index)++;

                if (strncmp(xmlStr[*index], "<", 1) != 0 && strncmp(xmlStr[*index], "</", 2) != 0) {
                    // This node has a value
                    strcpy(currentNode->tagValue, xmlStr[*index]);
                    (*index)++;
                }

                // Continue to find child nodes
                XmlNode* childNode = parseXML(xmlStr, index);
                while (childNode) {
                    addChild(currentNode, childNode);
                    childNode = parseXML(xmlStr, index);
                }
            }
        } else {
            (*index)++;
        }
    }
    return currentNode;
}

// Function to print the XML tree
void printXML(XmlNode* node, int level) {
    if (node == NULL) return;

    for (int i = 0; i < level; i++)
        printf("  ");
    
    printf("<%s>", node->tagName);
    if (strlen(node->tagValue) > 0) {
        printf("%s", node->tagValue);
    }
    printf("\n");

    for (int i = 0; i < node->childCount; i++) {
        printXML(node->children[i], level + 1);
    }

    for (int i = 0; i < level; i++)
        printf("  ");
    
    printf("</%s>\n", node->tagName);
}

// Cleanup function to free the XML nodes
void freeXmlNode(XmlNode* node) {
    if (node == NULL) return;

    for (int i = 0; i < node->childCount; i++) {
        freeXmlNode(node->children[i]);
    }
    free(node->children);
    free(node);
}

int main() {
    const char* xmlData[] = {
        "<root>",
        "<child1>Hello</child1>",
        "<child2>",
        "<subchild1>World</subchild1>",
        "<subchild2>!</subchild2>",
        "</child2>",
        "</root>",
        NULL
    };

    int index = 0;
    XmlNode* xmlTree = parseXML(xmlData, &index);
    
    printf("Parsed XML Structure:\n");
    printXML(xmlTree, 0);
    
    freeXmlNode(xmlTree); // Free the XML tree after use
    return 0;
}