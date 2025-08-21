//GPT-4o-mini DATASET v1.0 Category: Building a XML Parser ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TAG_NAME 100
#define MAX_TAG_VALUE 256
#define MAX_XML_SIZE 1024

typedef struct XMLNode {
    char tag[MAX_TAG_NAME];
    char value[MAX_TAG_VALUE];
    struct XMLNode *next_sibling;
    struct XMLNode *first_child;
} XMLNode;

XMLNode* createNode(const char* tag, const char* value) {
    XMLNode *node = (XMLNode*)malloc(sizeof(XMLNode));
    if (node == NULL) {
        perror("Failed to allocate memory for XMLNode");
        exit(EXIT_FAILURE);
    }
    strncpy(node->tag, tag, MAX_TAG_NAME - 1);
    strncpy(node->value, value, MAX_TAG_VALUE - 1);
    node->tag[MAX_TAG_NAME - 1] = '\0';
    node->value[MAX_TAG_VALUE - 1] = '\0';
    node->next_sibling = NULL;
    node->first_child = NULL;
    return node;
}

void freeXMLNode(XMLNode* node) {
    if (node) {
        freeXMLNode(node->first_child);
        freeXMLNode(node->next_sibling);
        free(node);
    }
}

void printXML(XMLNode* node, int level) {
    if (node == NULL) return;

    for (int i = 0; i < level; i++) {
        printf("  ");
    }
    printf("<%s>", node->tag);
    if (strlen(node->value) > 0) {
        printf("%s", node->value);
    }
    printf("\n");
    
    printXML(node->first_child, level + 1);
    
    for (int i = 0; i < level; i++) {
        printf("  ");
    }
    printf("</%s>\n", node->tag);
    
    printXML(node->next_sibling, level);
}

XMLNode* parseXML(const char* xml) {
    XMLNode* root = NULL;
    XMLNode* current = NULL;
    char tag[MAX_TAG_NAME];
    char value[MAX_TAG_VALUE];
    
    const char* pos = xml;
    while (*pos) {
        if (*pos == '<') {
            if (*(pos + 1) != '/') {  // Opening tag
                pos++;
                sscanf(pos, "%99[^>]", tag);
                pos += strlen(tag) + 1;

                current = createNode(tag, "");
                if (root == NULL) {
                    root = current;  // Set the root
                } else {
                    // Link as a child or sibling
                    if (current->next_sibling == NULL) {
                        current->next_sibling = current;
                    }
                }
            } else {  // Closing tag
                pos++;
                sscanf(pos, "%99[^>]", tag);
                pos += strlen(tag) + 1;

                // Assuming the value should be collected from previous sibling
                if (current != NULL) {
                    strncpy(current->value, value, MAX_TAG_VALUE - 1);
                    current->value[MAX_TAG_VALUE - 1] = '\0';
                    current = NULL;  // Reset current to mean finishing this tag
                }
            }
        } else if (*pos != '\0') {
            strncat(value, pos, 1);  // Collect the value character by character
        }
        pos++;
    }
    return root;
}

int main(int argc, char** argv) {
    const char* xml = "<root>Hello<child>World</child></root>";
    
    XMLNode *parsedXML = parseXML(xml);
    
    printf("Parsed XML Structure:\n");
    printXML(parsedXML, 0);

    freeXMLNode(parsedXML);  // Clean up
    return 0;
}