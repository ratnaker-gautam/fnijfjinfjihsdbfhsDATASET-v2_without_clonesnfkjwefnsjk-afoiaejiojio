//GPT-4o-mini DATASET v1.0 Category: Building a XML Parser ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TAG_SIZE 128
#define MAX_VALUE_SIZE 256
#define MAX_XML_SIZE 4096

typedef struct Node {
    char tag[MAX_TAG_SIZE];
    char value[MAX_VALUE_SIZE];
    struct Node *next;
    struct Node *child;
} Node;

Node* createNode(const char* tag, const char* value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    if (newNode == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    strncpy(newNode->tag, tag, MAX_TAG_SIZE);
    strncpy(newNode->value, value, MAX_VALUE_SIZE);
    newNode->next = NULL;
    newNode->child = NULL;
    return newNode;
}

void appendChild(Node* parent, Node* child) {
    if (parent->child == NULL) {
        parent->child = child;
    } else {
        Node* temp = parent->child;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = child;
    }
}

void freeNode(Node* node) {
    if (node) {
        freeNode(node->child);
        freeNode(node->next);
        free(node);
    }
}

void parseXML(const char* xml, Node** root) {
    char tag[MAX_TAG_SIZE];
    char value[MAX_VALUE_SIZE];
    const char* cursor = xml;
    Node* currentNode = NULL;
    Node* stack[32];
    int stackPointer = 0;

    while (*cursor) {
        if (*cursor == '<') {
            cursor++;
            if (*cursor == '/') { // Closing tag
                while (*cursor != '>') {
                    cursor++;
                }
                cursor++; // Skip '>'
                if (stackPointer > 0) {
                    stackPointer--;
                }
            } else { // Opening tag
                sscanf(cursor, "%127[^>]", tag);
                cursor += strlen(tag);
                while (*cursor != '>') {
                    cursor++;
                }
                cursor++; // Skip '>'
                if (*cursor == '<') { // Empty tag
                    currentNode = createNode(tag, "");
                } else { // Tag with value
                    sscanf(cursor, "%255[^<]", value);
                    cursor += strlen(value);
                    currentNode = createNode(tag, value);
                }
                if (*root == NULL) {
                    *root = currentNode;
                } else if (stackPointer > 0) {
                    appendChild(stack[stackPointer - 1], currentNode);
                }
                stack[stackPointer++] = currentNode;
            }
        } else {
            cursor++;
        }
    }
}

void printXML(Node* node, int level) {
    if (node) {
        for (int i = 0; i < level; i++) {
            printf("  ");
        }
        printf("<%s>", node->tag);
        if (strlen(node->value) > 0) {
            printf("%s", node->value);
        }
        printf("\n");
        printXML(node->child, level + 1);
        for (int i = 0; i < level; i++) {
            printf("  ");
        }
        printf("</%s>\n", node->tag);
        printXML(node->next, level);
    }
}

int main() {
    const char* xmlInput =
        "<root>"
        "<child1>Hello</child1>"
        "<child2>World</child2>"
        "<child3><subchild>Nested</subchild></child3>"
        "</root>";

    Node* root = NULL;
    parseXML(xmlInput, &root);
    printXML(root, 0);
    freeNode(root);

    return 0;
}