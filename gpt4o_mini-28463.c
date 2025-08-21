//GPT-4o-mini DATASET v1.0 Category: Building a XML Parser ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 100
#define MAX_TAG_LENGTH 100
#define MAX_VALUE_LENGTH 100

typedef struct Node {
    char tag[MAX_TAG_LENGTH];
    char value[MAX_VALUE_LENGTH];
    struct Node* children[MAX_NODES];
    int child_count;
} Node;

Node* createNode(const char* tag) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    if (newNode) {
        strncpy(newNode->tag, tag, MAX_TAG_LENGTH);
        newNode->tag[MAX_TAG_LENGTH - 1] = '\0'; // Ensure null-termination
        newNode->child_count = 0;
        newNode->value[0] = '\0';  // Initialize with empty value
    }
    return newNode;
}

void addChild(Node* parent, Node* child) {
    if (parent->child_count < MAX_NODES) {
        parent->children[parent->child_count++] = child;
    } else {
        fprintf(stderr, "Error: Maximum child nodes exceeded for tag %s\n", parent->tag);
    }
}

void parseXML(const char* xml, Node** root) {
    char* temp = strdup(xml);
    char* tag_start;
    char* tag_end;
    char* value_start;
    char* value_end;
    Node* currentNode = NULL;

    tag_start = strstr(temp, "<");
    while (tag_start != NULL) {
        tag_end = strstr(tag_start, ">");
        if (tag_end == NULL) break;

        *tag_end = '\0';
        if (tag_start[1] != '/') { // opening tag
            char tagName[MAX_TAG_LENGTH];
            sscanf(tag_start + 1, "%s", tagName);
            Node* newNode = createNode(tagName);

            if (currentNode) {
                addChild(currentNode, newNode);
            } else {
                *root = newNode;
            }

            currentNode = newNode;
        } else { // closing tag
            currentNode = NULL; // For simplicity, let's ignore closing tags
        }

        tag_start = strstr(tag_end + 1, "<");
    }

    free(temp);
}

void printXML(Node* node, int depth) {
    if (!node) return;
    for (int i = 0; i < depth; i++) {
        printf("  ");
    }
    printf("<%s>\n", node->tag);
    for (int i = 0; i < node->child_count; i++) {
        printXML(node->children[i], depth + 1);
    }
    for (int i = 0; i < depth; i++) {
        printf("  ");
    }
    printf("</%s>\n", node->tag);
}

void freeXML(Node* node) {
    if (!node) return;
    for (int i = 0; i < node->child_count; i++) {
        freeXML(node->children[i]);
    }
    free(node);
}

int main() {
    const char* xmlData = "<root><child1><subchild>A</subchild></child1><child2>B</child2></root>";
    Node* root = NULL;

    parseXML(xmlData, &root);

    printf("Parsed XML structure:\n");
    printXML(root, 0);

    freeXML(root);
    return 0;
}