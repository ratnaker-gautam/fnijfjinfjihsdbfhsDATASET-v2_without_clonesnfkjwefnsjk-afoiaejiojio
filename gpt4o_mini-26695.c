//GPT-4o-mini DATASET v1.0 Category: Building a XML Parser ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODE_NAME 100
#define MAX_BUFFER 1024

typedef struct XmlNode {
    char name[MAX_NODE_NAME];
    char value[MAX_BUFFER];
    struct XmlNode *next;
    struct XmlNode *child;
} XmlNode;

// Function to create a new XML node
XmlNode* createNode(const char *name) {
    XmlNode *node = (XmlNode *)malloc(sizeof(XmlNode));
    if (node == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    strncpy(node->name, name, MAX_NODE_NAME);
    node->value[0] = '\0'; // Initialize value
    node->next = NULL;
    node->child = NULL;
    return node;
}

// Function to parse a simple XML string
XmlNode* parseXml(const char *xml) {
    XmlNode *root = NULL, *current = NULL;
    char buffer[MAX_BUFFER];
    int i = 0, isTag = 0;
    
    while (*xml) {
        if (*xml == '<') {
            // End of value
            if (i > 0 && current) {
                buffer[i] = '\0';
                strncpy(current->value, buffer, MAX_BUFFER);
                i = 0;
            }
            
            // Handle closing tag
            if (*(xml + 1) == '/') {
                // Move up in tree
                if (current) {
                    current = current->next;
                }
            } else {
                // Get tag name
                xml++;
                char tagName[MAX_NODE_NAME];
                int j = 0;

                while (*xml && *xml != '>' && *xml != ' ') {
                    tagName[j++] = *xml++;
                }
                tagName[j] = '\0';

                // Create new node
                XmlNode *newNode = createNode(tagName);
                if (!root) {
                    root = newNode; // Set root if not already set
                }
                if (current) {
                    // Link to child
                    current->child = newNode;
                }
                current = newNode; // Move to new node
            }
            isTag = 1;
        } else if (*xml == '>') {
            isTag = 0; // Finished processing a tag
        } else if (!isTag) {
            // Collect value
            if (i < MAX_BUFFER - 1) {
                buffer[i++] = *xml;
            }
        }
        xml++;
    }

    return root;
}

// Recursive function to print XML nodes
void printXml(XmlNode *node, int depth) {
    if (node == NULL) return;

    // Print indentation for readability
    for (int i = 0; i < depth; i++) {
        printf("  ");
    }
    
    printf("<%s>", node->name);
    if (node->value[0] != '\0') {
        printf("%s", node->value);
    }
    printf("\n");

    // Recursively print children
    printXml(node->child, depth + 1);
    printXml(node->next, depth);
}

// Function to free the parsed XML structure
void freeXml(XmlNode *node) {
    if (node == NULL) return;

    freeXml(node->child);
    freeXml(node->next);
    free(node);
}

int main() {
    const char *xmlData = "<root><child>Hello</child><child>World</child></root>";

    // Parse the XML
    XmlNode *xmlTree = parseXml(xmlData);
    
    // Print the XML structure
    printf("Parsed XML structure:\n");
    printXml(xmlTree, 0);
    
    // Free allocated memory
    freeXml(xmlTree);

    return 0;
}