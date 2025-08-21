//GPT-4o-mini DATASET v1.0 Category: Building a XML Parser ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TAG_NAME_LENGTH 100
#define MAX_CONTENT_LENGTH 256

typedef struct XmlNode {
    char tagName[MAX_TAG_NAME_LENGTH];
    char content[MAX_CONTENT_LENGTH];
    struct XmlNode* next;
    struct XmlNode* child;
} XmlNode;

XmlNode* createNode(const char* tagName, const char* content) {
    XmlNode* newNode = (XmlNode*)malloc(sizeof(XmlNode));
    if (!newNode) {
        perror("Failed to allocate memory for new node.");
        return NULL;
    }
    strncpy(newNode->tagName, tagName, MAX_TAG_NAME_LENGTH);
    strncpy(newNode->content, content, MAX_CONTENT_LENGTH);
    newNode->next = NULL;
    newNode->child = NULL;
    return newNode;
}

void freeXmlNode(XmlNode* node) {
    if (node) {
        freeXmlNode(node->child);
        freeXmlNode(node->next);
        free(node);
    }
}

void printXmlNode(XmlNode* node, int depth) {
    if (!node) return;
    
    for (int i = 0; i < depth; i++) {
        printf("  ");
    }
    printf("<%s>", node->tagName);
    if (strlen(node->content) > 0) {
        printf("%s", node->content);
    }
    printf("\n");
    
    if (node->child) {
        printXmlNode(node->child, depth + 1);
    }

    for (int i = 0; i < depth; i++) {
        printf("  ");
    }
    printf("</%s>\n", node->tagName);
    
    printXmlNode(node->next, depth);
}

int parseXml(const char* filename, XmlNode** root) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        perror("Could not open file");
        return -1;
    }
    
    char line[MAX_CONTENT_LENGTH];
    XmlNode* current = NULL;
    XmlNode* lastNode = NULL;

    while (fgets(line, sizeof(line), file)) {
        char tagName[MAX_TAG_NAME_LENGTH];
        char content[MAX_CONTENT_LENGTH] = "";

        // Check if it is a starting tag
        if (sscanf(line, "<%99[^>]>", tagName) == 1) {
            current = createNode(tagName, content);
            if (lastNode) {
                lastNode->next = current;
            } else {
                *root = current;
            }
            lastNode = current;
        } 
        // Check for content in the same line or in subsequent lines
        else if (sscanf(line, "%255[^<]", content) == 1 && current) {
            strncpy(current->content, content, MAX_CONTENT_LENGTH);
        }
        // Check if it is an ending tag
        else if (sscanf(line, "</%99[^>]", tagName) == 1) {
            if (lastNode && strcmp(lastNode->tagName, tagName) == 0) {
                lastNode = lastNode->next; // Move up through the nodes
            } else {
                perror("Mismatched ending tag");
                fclose(file);
                return -1;
            }
        }
    }
    fclose(file);
    return 0;
}

int main(int argc, char* argv[]) {
    if (argc != 2) {
        printf("Usage: %s <file.xml>\n", argv[0]);
        return EXIT_FAILURE;
    }

    XmlNode* root = NULL;
    if (parseXml(argv[1], &root) != 0) {
        return EXIT_FAILURE;
    }

    printXmlNode(root, 0);
    freeXmlNode(root);

    return EXIT_SUCCESS;
}