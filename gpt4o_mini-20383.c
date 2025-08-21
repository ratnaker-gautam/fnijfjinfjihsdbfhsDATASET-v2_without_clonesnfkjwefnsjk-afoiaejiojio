//GPT-4o-mini DATASET v1.0 Category: Building a XML Parser ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TAG_NAME 100
#define MAX_CONTENT 1024

typedef struct XmlNode {
    char tagName[MAX_TAG_NAME];
    char content[MAX_CONTENT];
    struct XmlNode *next;
    struct XmlNode *child;
} XmlNode;

XmlNode *createNode(const char *tagName, const char *content) {
    XmlNode *node = (XmlNode *)malloc(sizeof(XmlNode));
    if (node == NULL) {
        perror("Failed to allocate memory for XmlNode");
        exit(EXIT_FAILURE);
    }
    strncpy(node->tagName, tagName, MAX_TAG_NAME);
    strncpy(node->content, content, MAX_CONTENT);
    node->next = NULL;
    node->child = NULL;
    return node;
}

void freeNode(XmlNode *node) {
    if (node) {
        freeNode(node->child);
        freeNode(node->next);
        free(node);
    }
}

void addChild(XmlNode *parent, XmlNode *child) {
    if (!parent->child) {
        parent->child = child;
    } else {
        XmlNode *sibling = parent->child;
        while (sibling->next) {
            sibling = sibling->next;
        }
        sibling->next = child;
    }
}

void printXml(XmlNode *node, int indent) {
    if (node) {
        for (int i = 0; i < indent; i++)
            printf(" ");
        printf("<%s>%s\n", node->tagName, *node->content ? node->content : "");
        printXml(node->child, indent + 2);
        for (int i = 0; i < indent; i++)
            printf(" ");
        printf("</%s>\n", node->tagName);
        printXml(node->next, indent);
    }
}

XmlNode *parseXml(const char *xml) {
    const char *ptr = xml;
    XmlNode *root = NULL, *current = NULL;
    char tagName[MAX_TAG_NAME], content[MAX_CONTENT];
    int inTag = 0, inContent = 0, index = 0;

    while (*ptr) {
        if (*ptr == '<') {
            if (inContent) {
                content[index] = '\0';
                if (current) {
                    strncpy(current->content, content, MAX_CONTENT);
                }
                inContent = 0;
                index = 0;
            }
            inTag = 1; 
            ptr++;
            int tagIndex = 0;
            while (*ptr && *ptr != '>') {
                tagName[tagIndex++] = *ptr++;
            }
            tagName[tagIndex] = '\0';
            if (*ptr == '>') ptr++;
            XmlNode *newNode = createNode(tagName, "");
            if (!root) {
                root = newNode;
            }
            if (current) {
                addChild(current, newNode);
            }
            current = newNode; 
        } else if (*ptr == '>') {
            inTag = 0;
        } else {
            if (!inTag) {
                inContent = 1;
                content[index++] = *ptr;
            }
        }
        ptr++;
    }
    if (current) {
        // Assign any leftover content to the last node
        content[index] = '\0';
        if (current) {
            strncpy(current->content, content, MAX_CONTENT);
        }
    }
    
    return root;
}

int main() {
    const char *xmlString = "<root><child>Hello</child><child>World</child></root>";
    
    XmlNode *xmlTree = parseXml(xmlString);
    
    printf("Parsed XML Structure:\n");
    printXml(xmlTree, 0);
    
    freeNode(xmlTree);
    return 0;
}