//GPT-4o-mini DATASET v1.0 Category: Building a XML Parser ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TAG_NAME_LENGTH 100
#define MAX_BUFFER_SIZE 1024

typedef struct XMLNode {
    char tagName[MAX_TAG_NAME_LENGTH];
    char content[MAX_BUFFER_SIZE];
    struct XMLNode *next;
    struct XMLNode *child;
} XMLNode;

XMLNode* createNode(const char* tagName) {
    XMLNode* newNode = (XMLNode*)malloc(sizeof(XMLNode));
    if (newNode == NULL) {
        fprintf(stderr, "Error allocating memory for XML Node.\n");
        exit(EXIT_FAILURE);
    }
    strncpy(newNode->tagName, tagName, MAX_TAG_NAME_LENGTH);
    newNode->tagName[MAX_TAG_NAME_LENGTH - 1] = '\0'; // Ensure null termination
    newNode->content[0] = '\0'; // Initialize content to an empty string
    newNode->next = NULL;
    newNode->child = NULL;
    return newNode;
}

void freeXMLTree(XMLNode* root) {
    if (root) {
        freeXMLTree(root->child);
        freeXMLTree(root->next);
        free(root);
    }
}

void addChild(XMLNode* parent, XMLNode* child) {
    if (!parent || !child) {
        return;
    }
    if (parent->child == NULL) {
        parent->child = child;
    } else {
        XMLNode* current = parent->child;
        while (current->next) {
            current = current->next;
        }
        current->next = child;
    }
}

void parseXML(const char* filename, XMLNode** root) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Error opening file: %s\n", filename);
        exit(EXIT_FAILURE);
    }
    
    char buffer[MAX_BUFFER_SIZE];
    XMLNode* currentNode = NULL;

    while (fgets(buffer, MAX_BUFFER_SIZE, file)) {
        char* tagStart = strchr(buffer, '<');
        char* tagEnd = strchr(buffer, '>');
        
        if (!tagStart || !tagEnd) {
            continue; // Skip lines without tags
        }
        
        *tagEnd = '\0'; // Null terminate the tag
        
        if (tagStart[1] != '/') { // Not a closing tag
            char* tagName = tagStart + 1;
            XMLNode* newNode = createNode(tagName);
            if (!currentNode) {
                *root = newNode;
            } else {
                addChild(currentNode, newNode);
            }
            currentNode = newNode;
        } else { // Closing tag
            currentNode = currentNode->next ? currentNode->next : NULL;
        }
        
        // Collecting content
        if (tagEnd[1]) {
            strncat(currentNode->content, tagEnd + 1, MAX_BUFFER_SIZE - strlen(currentNode->content) - 1);
        }
    }
    
    fclose(file);
}

void printXML(XMLNode* root, int indent) {
    if (!root) {
        return;
    }
    
    for (int i = 0; i < indent; ++i) {
        printf("  ");
    }
    
    printf("<%s>%s</%s>\n", root->tagName, root->content, root->tagName);
    
    XMLNode* child = root->child;
    while (child) {
        printXML(child, indent + 1);
        child = child->next;
    }
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <xml_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    XMLNode* root = NULL;
    parseXML(argv[1], &root);
    printXML(root, 0);
    freeXMLTree(root);

    return EXIT_SUCCESS;
}