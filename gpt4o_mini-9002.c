//GPT-4o-mini DATASET v1.0 Category: Building a XML Parser ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TAG_SIZE 64
#define MAX_VALUE_SIZE 256
#define MAX_XML_SIZE 1024

typedef struct Node {
    char tag[MAX_TAG_SIZE];
    char value[MAX_VALUE_SIZE];
    struct Node* next;
    struct Node* child;
} Node;

Node* createNode(const char* tag, const char* value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    if (newNode == NULL) {
        fprintf(stderr, "Memory allocation error\n");
        exit(EXIT_FAILURE);
    }
    strncpy(newNode->tag, tag, MAX_TAG_SIZE);
    strncpy(newNode->value, value, MAX_VALUE_SIZE);
    newNode->next = NULL;
    newNode->child = NULL;
    return newNode;
}

void addChild(Node* parent, Node* child) {
    child->next = parent->child;
    parent->child = child;
}

void freeNode(Node* node) {
    if (node) {
        freeNode(node->child);
        freeNode(node->next);
        free(node);
    }
}

void printXML(Node* node, int level) {
    if (node) {
        for (int i = 0; i < level; i++) {
            printf("  ");
        }
        printf("<%s>%s</%s>\n", node->tag, node->value, node->tag);
        printXML(node->child, level + 1);
        printXML(node->next, level);
    }
}

Node* parseXML(const char* xml) {
    Node* head = NULL;
    Node* current = NULL;
    char tag[MAX_TAG_SIZE] = {0};
    char value[MAX_VALUE_SIZE] = {0};
    int i = 0, j = 0, isValue = 0;

    while (xml[i] != '\0') {
        if (xml[i] == '<') {
            if (xml[i + 1] != '/') {
                i++;
                j = 0;
                while (xml[i] != '>' && xml[i] != '\0') {
                    tag[j++] = xml[i++];
                }
                tag[j] = '\0';
                Node* newNode = createNode(tag, "");
                if (head == NULL) {
                    head = newNode;
                } else {
                    addChild(current, newNode);
                }
                current = newNode;
            } else {
                i++; // Skip '/'
                while (xml[i] != '>' && xml[i] != '\0') {
                    i++;
                }
                if (current->value[0] == '\0' && !isValue) {
                    strcpy(current->value, "Empty Value");
                }
                current = current->next; // Move back to previous node
            }
        } else if (xml[i] != '\0') {
            j = 0;
            while (xml[i] != '<' && xml[i] != '\0') {
                value[j++] = xml[i++];
            }
            value[j] = '\0';
            if (current != NULL) {
                strcpy(current->value, value);
                isValue = 1;
            }
        }
        i++;
    }

    return head;
}

int main(int argc, char** argv) {
    char xmlInput[MAX_XML_SIZE] = "<book><title>C Programming</title><author>Anonymous</author></book>";
    
    Node* xmlTree = parseXML(xmlInput);
    printXML(xmlTree, 0);

    freeNode(xmlTree);
    return 0;
}