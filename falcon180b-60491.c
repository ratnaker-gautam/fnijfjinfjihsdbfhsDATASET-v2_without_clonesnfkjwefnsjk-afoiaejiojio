//Falcon-180B DATASET v1.0 Category: Building a XML Parser ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODE_SIZE 100

typedef struct node {
    char name[MAX_NODE_SIZE];
    char value[MAX_NODE_SIZE];
    struct node* next;
} Node;

Node* createNode(char* name, char* value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    strcpy(newNode->name, name);
    strcpy(newNode->value, value);
    newNode->next = NULL;
    return newNode;
}

Node* addChildNode(Node* parent, char* name, char* value) {
    Node* newChild = createNode(name, value);
    if (parent->next == NULL) {
        parent->next = newChild;
    } else {
        Node* current = parent->next;
        while (current->next!= NULL) {
            current = current->next;
        }
        current->next = newChild;
    }
    return newChild;
}

void printNode(Node* node, int level) {
    for (int i = 0; i < level; i++) {
        printf("  ");
    }
    printf("%s = %s\n", node->name, node->value);
    if (node->next!= NULL) {
        level++;
        Node* current = node->next;
        while (current!= NULL) {
            printNode(current, level);
            current = current->next;
        }
    }
}

int main() {
    FILE* xmlFile = fopen("example.xml", "r");
    if (xmlFile == NULL) {
        printf("Error opening XML file.\n");
        exit(1);
    }

    char line[MAX_NODE_SIZE];
    Node* root = NULL;
    while (fgets(line, MAX_NODE_SIZE, xmlFile)!= NULL) {
        char* nodeName = strtok(line, " \t\r\n\"");
        if (nodeName == NULL) {
            continue;
        }

        char* nodeValue = strtok(NULL, " \t\r\n\"");
        if (nodeValue == NULL) {
            continue;
        }

        Node* newNode = createNode(nodeName, nodeValue);
        if (root == NULL) {
            root = newNode;
        } else {
            Node* current = root;
            while (current->next!= NULL) {
                current = current->next;
            }
            current->next = newNode;
        }
    }

    printNode(root, 0);

    fclose(xmlFile);
    return 0;
}