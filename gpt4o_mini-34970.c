//GPT-4o-mini DATASET v1.0 Category: Building a XML Parser ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_XML_SIZE 1024
#define MAX_TAG_NAME_SIZE 64
#define MAX_VALUE_SIZE 256

typedef struct XmlNode {
    char tag[MAX_TAG_NAME_SIZE];
    char value[MAX_VALUE_SIZE];
    struct XmlNode *next;
    struct XmlNode *children;
} XmlNode;

XmlNode* createNode(const char *tag, const char *value) {
    XmlNode *node = (XmlNode *)malloc(sizeof(XmlNode));
    if (node == NULL) {
        perror("Failed to allocate memory for XML node");
        exit(EXIT_FAILURE);
    }
    strncpy(node->tag, tag, MAX_TAG_NAME_SIZE);
    strncpy(node->value, value, MAX_VALUE_SIZE);
    node->next = NULL;
    node->children = NULL;
    return node;
}

void freeXmlNode(XmlNode *node) {
    if (node) {
        XmlNode *current = node->children;
        while (current) {
            XmlNode *next = current->next;
            freeXmlNode(current);
            current = next;
        }
        free(node);
    }
}

void parseXML(const char *xml, XmlNode **root) {
    const char *ptr = xml;
    XmlNode *currentNode = NULL;
    XmlNode *parentNode = NULL;

    while (*ptr) {
        if (*ptr == '<') {
            ptr++;
            if (*ptr == '/') {  // Closing tag
                while (*ptr && *ptr != '>') ptr++; // Skip to '>'
                if (*ptr) ptr++;  // Skip '>'
                // Set currentNode to parentNode
                currentNode = parentNode;
                parentNode = NULL;  // Reset parentNode
            } else { // Opening tag
                char tag[MAX_TAG_NAME_SIZE] = {0};
                char value[MAX_VALUE_SIZE] = {0};
                int isEmptyTag = 1;

                // Read tag name
                int i = 0;
                while (*ptr && *ptr != ' ' && *ptr != '>') {
                    tag[i++] = *ptr++;
                }
                tag[i] = '\0';

                // Read value until we reach a closing tag
                while (*ptr && *ptr != '>') {
                    ptr++;
                }
                
                // Handle empty tag immediately closing
                if (*(ptr - 1) == '/') {
                    isEmptyTag = 1;
                }

                if (*ptr) ptr++;  // Skip '>'

                if (!isEmptyTag) {
                    while (*ptr && *ptr != '<') {
                        if (i < MAX_VALUE_SIZE - 1) {
                            value[i++] = *ptr++;
                        }
                    }
                    value[i] = '\0';
                }

                // Create new node
                XmlNode *newNode = createNode(tag, value);
                if (currentNode == NULL) {
                    *root = newNode;  // Set root node
                    currentNode = newNode;
                } else {
                    currentNode->children = newNode;  // Link as child
                    if (parentNode) {
                        newNode->next = parentNode->next;  // Link sibling
                    }
                    parentNode->next = newNode;
                }

                // Set parentNode for children
                if (!isEmptyTag) {
                    parentNode = currentNode;
                    currentNode = newNode;
                }
            }
        }
        ptr++;
    }
}

void printXml(XmlNode *node, int depth) {
    if (node) {
        for (int i = 0; i < depth; i++) printf("  ");  // Indent
        printf("<%s>", node->tag);
        if (strlen(node->value) > 0) {
            printf("%s</%s>\n", node->value, node->tag);
        } else {
            printf(">\n");
        }
        if (node->children) {
            printXml(node->children, depth + 1);
        }
        if (strlen(node->value) == 0) {
            for (int i = 0; i < depth; i++) printf("  ");  // Indent
            printf("</%s>\n", node->tag);
        }
        printXml(node->next, depth);
    }
}

int main() {
    const char *xml = "<book><title>Example XML Parser</title><author>John Doe</author></book>";
    XmlNode *root = NULL;

    parseXML(xml, &root);
    printXml(root, 0);

    freeXmlNode(root);
    return 0;
}