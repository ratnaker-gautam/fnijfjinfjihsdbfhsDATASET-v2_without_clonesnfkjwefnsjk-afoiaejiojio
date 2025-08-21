//GPT-4o-mini DATASET v1.0 Category: Building a XML Parser ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TAG_NAME 100
#define MAX_VALUE_SIZE 256
#define MAX_XML_SIZE 4096

typedef struct XMLNode {
    char tagName[MAX_TAG_NAME];
    char value[MAX_VALUE_SIZE];
    struct XMLNode* next;
    struct XMLNode* child;
} XMLNode;

XMLNode* createNode(const char* tagName, const char* value) {
    XMLNode* node = (XMLNode*) malloc(sizeof(XMLNode));
    if (node) {
        strcpy(node->tagName, tagName);
        strcpy(node->value, value);
        node->next = NULL;
        node->child = NULL;
    }
    return node;
}

void freeNode(XMLNode* node) {
    if (node) {
        freeNode(node->child);
        freeNode(node->next);
        free(node);
    }
}

void appendChild(XMLNode* parent, XMLNode* child) {
    if (!parent->child) {
        parent->child = child;
    } else {
        XMLNode* temp = parent->child;
        while (temp->next) {
            temp = temp->next;
        }
        temp->next = child;
    }
}

void printXML(XMLNode* node, int indent) {
    if (!node) return;

    for (int i = 0; i < indent; ++i) {
        printf("  ");
    }
    printf("<%s>", node->tagName);
    if (strlen(node->value) > 0) {
        printf("%s", node->value);
    }
    printf("\n");

    printXML(node->child, indent + 1);
    for (int i = 0; i < indent; ++i) {
        printf("  ");
    }
    printf("</%s>\n", node->tagName);
    printXML(node->next, indent);
}

XMLNode* parseXML(const char* xmlContent) {
    XMLNode* root = NULL;
    XMLNode* currentNode = NULL;
    char tagName[MAX_TAG_NAME];
    char value[MAX_VALUE_SIZE];
    const char* pos = xmlContent;

    while (*pos) {
        if (*pos == '<') {
            if (*(pos + 1) == '/') { // Closing tag
                pos = strchr(pos, '>') + 1;
                if (!currentNode) break; // Error if closing tag without opening
                currentNode = NULL; // Move up
            } else { // Opening tag
                pos++;
                char* endTag = strchr(pos, '>');
                if (!endTag) break; // Error: no closing '>'
                int tagLength = endTag - pos;
                strncpy(tagName, pos, tagLength);
                tagName[tagLength] = '\0';
                pos = endTag + 1;

                // Get the value, if any
                char* valueEnd = strchr(pos, '<');
                if (valueEnd) {
                    int valueLength = valueEnd - pos;
                    strncpy(value, pos, valueLength);
                    value[valueLength] = '\0';
                    pos = valueEnd;
                } else {
                    value[0] = '\0'; // No value
                }

                // Create node
                XMLNode* newNode = createNode(tagName, value);
                if (!root) {
                    root = newNode; // First node
                } else {
                    appendChild(currentNode, newNode);
                }
                currentNode = newNode; // Update current node
            }
        } else {
            pos++;
        }
    }
    return root;
}

int main() {
    const char* xmlContent = 
        "<root>"
        "<child>Hello World</child>"
        "<child>"
        "<subchild>Nested Value</subchild>"
        "</child>"
        "</root>";

    XMLNode* xmlTree = parseXML(xmlContent);
    printXML(xmlTree, 0);
    freeNode(xmlTree);
    return 0;
}