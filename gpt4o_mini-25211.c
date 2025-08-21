//GPT-4o-mini DATASET v1.0 Category: Building a XML Parser ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TAG_LENGTH 100
#define MAX_VALUE_LENGTH 200
#define MAX_XML_SIZE 2048

typedef struct Node {
    char tag[MAX_TAG_LENGTH];
    char value[MAX_VALUE_LENGTH];
    struct Node* next;
    struct Node* child;
} Node;

Node* createNode(const char* tag, const char* value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    if (newNode == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(1);
    }
    strncpy(newNode->tag, tag, MAX_TAG_LENGTH);
    strncpy(newNode->value, value, MAX_VALUE_LENGTH);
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

void printXML(Node* node, int indent) {
    if (!node) return;
    
    for (int i = 0; i < indent; i++) printf("  ");
    
    if (strlen(node->value) > 0) {
        printf("<%s>%s</%s>\n", node->tag, node->value, node->tag);
    } else {
        printf("<%s>\n", node->tag);
        printXML(node->child, indent + 1);
        for (int i = 0; i < indent; i++) printf("  ");
        printf("</%s>\n", node->tag);
    }
    
    printXML(node->next, indent);
}

Node* parseXML(const char* xml) {
    Node* root = NULL;
    Node* currentNode = NULL;
    char tag[MAX_TAG_LENGTH];
    char value[MAX_VALUE_LENGTH];
    int i = 0, j = 0;
    int readingValue = 0;
    
    while (xml[i] != '\0') {
        if (xml[i] == '<') {
            if (xml[i + 1] == '/') { // close tag
                i += 2;
                while (xml[i] != '>') {
                    i++;
                }
                i++;
                readingValue = 0; // end value reading
            } else { // open tag
                j = 0;
                i++; // move past '<'
                while (xml[i] != '>' && xml[i] != ' ') {
                    if (xml[i] == '/') {
                        i++;
                        break; // self-closing tag
                    }
                    tag[j++] = xml[i++];
                }
                tag[j] = '\0';
                
                if (xml[i - 1] != '/') { // not a self-closing tag
                    Node* newNode = createNode(tag, "");
                    if (!root) {
                        root = newNode;
                    } else {
                        appendChild(currentNode, newNode);
                    }
                    currentNode = newNode;
                    readingValue = 1;
                }
            }
        } else if (readingValue) {
            j = 0;
            while (xml[i] != '<' && xml[i] != '\0') {
                value[j++] = xml[i++];
            }
            value[j] = '\0';
            if (currentNode) {
                strncpy(currentNode->value, value, MAX_VALUE_LENGTH);
            }
        } else {
            i++;
        }
    }
    return root;
}

int main() {
    const char* xmlInput = "<book><title>XML Parser</title><author>John Doe</author></book>";
    Node* xmlTree = parseXML(xmlInput);
    printf("Parsed XML Structure:\n");
    printXML(xmlTree, 0);
    freeNode(xmlTree);
    return 0;
}