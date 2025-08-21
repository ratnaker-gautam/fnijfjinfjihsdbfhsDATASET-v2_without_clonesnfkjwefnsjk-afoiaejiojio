//GPT-4o-mini DATASET v1.0 Category: Building a XML Parser ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TAG_NAME 100
#define MAX_VALUE_LENGTH 256

typedef struct XMLNode {
    char tag[MAX_TAG_NAME];
    char value[MAX_VALUE_LENGTH];
    struct XMLNode *parent;
    struct XMLNode *children;
    struct XMLNode *nextSibling;
} XMLNode;

XMLNode* createNode(const char* tag, const char* value) {
    XMLNode* newNode = (XMLNode*) malloc(sizeof(XMLNode));
    if (!newNode) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    strncpy(newNode->tag, tag, MAX_TAG_NAME);
    strncpy(newNode->value, value, MAX_VALUE_LENGTH);
    newNode->parent = NULL;
    newNode->children = NULL;
    newNode->nextSibling = NULL;
    return newNode;
}

void destroyNode(XMLNode* node) {
    if (node) {
        if (node->children) {
            destroyNode(node->children);
        }
        if (node->nextSibling) {
            destroyNode(node->nextSibling);
        }
        free(node);
    }
}

void appendChild(XMLNode* parent, XMLNode* child) {
    if (parent->children == NULL) {
        parent->children = child;
    } else {
        XMLNode* sibling = parent->children;
        while (sibling->nextSibling != NULL) {
            sibling = sibling->nextSibling;
        }
        sibling->nextSibling = child;
    }
    child->parent = parent;
}

void parseXML(const char* xml, XMLNode** root) {
    const char* tagStart;
    const char* tagEnd;
    const char* valueStart;
    const char* valueEnd;

    while ((tagStart = strchr(xml, '<')) != NULL) {
        tagEnd = strchr(tagStart, '>');
        if (!tagEnd) break;

        if (*(tagStart + 1) == '/') { // Closing tag
            return;
        }

        char tag[MAX_TAG_NAME];
        strncpy(tag, tagStart + 1, tagEnd - tagStart - 1);
        tag[tagEnd - tagStart - 1] = '\0';

        valueStart = tagEnd + 1;
        valueEnd = strchr(valueStart, '<');
        if (!valueEnd) break;

        char value[MAX_VALUE_LENGTH];
        strncpy(value, valueStart, valueEnd - valueStart);
        value[valueEnd - valueStart] = '\0';

        XMLNode* newNode = createNode(tag, value);
        if (!*root) {
            *root = newNode;
        } else {
            appendChild(*root, newNode);
        }

        xml = valueEnd;
    }
}

void printXMLNode(XMLNode* node, int depth) {
    if (!node) return;

    for (int i = 0; i < depth; i++) {
        printf("  ");
    }
    printf("<%s>%s</%s>\n", node->tag, node->value, node->tag);

    printXMLNode(node->children, depth + 1);
    printXMLNode(node->nextSibling, depth);
}

void freeXMLTree(XMLNode* root) {
    destroyNode(root);
}

int main() {
    const char* xmlData = "<root><child1>Value1</child1><child2>Value2</child2></root>";
    XMLNode* root = NULL;

    parseXML(xmlData, &root);
    printf("Parsed XML Structure:\n");
    printXMLNode(root, 0);
    
    freeXMLTree(root);
    return 0;
}