//GPT-4o-mini DATASET v1.0 Category: Building a XML Parser ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TAG_LENGTH 64
#define MAX_DATA_LENGTH 256

typedef struct Node {
    char tag[MAX_TAG_LENGTH];
    char data[MAX_DATA_LENGTH];
    struct Node *next;
    struct Node *child;
} Node;

Node* createNode(const char* tag, const char* data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    if (!newNode) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    strcpy(newNode->tag, tag);
    strcpy(newNode->data, data);
    newNode->next = NULL;
    newNode->child = NULL;
    return newNode;
}

void insertChild(Node* parent, Node* child) {
    if (parent->child == NULL) {
        parent->child = child;
    } else {
        Node* temp = parent->child;
        while (temp->next) {
            temp = temp->next;
        }
        temp->next = child;
    }
}

void freeTree(Node* root) {
    if (root == NULL) return;
    freeTree(root->child);
    freeTree(root->next);
    free(root);
}

void printTree(Node* node, int depth) {
    if (node == NULL) return;
    
    for (int i = 0; i < depth; i++)
        printf("\t"); // Indent

    printf("<%s>%s</%s>\n", node->tag, node->data[0] ? node->data : "", node->tag);

    if (node->child) {
        printTree(node->child, depth + 1);
    }
    
    printTree(node->next, depth);
}

char* trimWhitespace(char* str) {
    char* end;

    while (isspace((unsigned char)*str)) str++;

    if (*str == 0) return str;

    end = str + strlen(str) - 1;
    while (end > str && isspace((unsigned char)*end)) end--;

    *(end + 1) = '\0';

    return str;
}

Node* parseXML(const char* xml) {
    Node* root = NULL;
    Node* current = NULL;
    char tag[MAX_TAG_LENGTH];
    char data[MAX_DATA_LENGTH];
    int i = 0, dataIndex = 0;

    while (xml[i]) {
        if (xml[i] == '<') {
            // Closing tag
            if (xml[i + 1] == '/') {
                i += 2; // Skip "</"
                while (xml[i] && xml[i] != '>') {
                    i++;
                }
                i++; // Skip '>'
                current = current->next; // Moves back up the tree
            }
            // Opening tag
            else {
                i++; // Skip '<'
                int j = 0;
                while (xml[i] && xml[i] != '>') {
                    tag[j++] = xml[i++];
                }
                tag[j] = '\0';
                i++; // Skip '>'

                // Initialize the new node
                Node* newNode = createNode(trimWhitespace(tag), "");
                if (root == NULL) {
                    root = newNode;
                } else {
                    insertChild(current, newNode);
                }
                current = newNode;
                dataIndex = 0;
            }
        } else {
            // Data content
            while (xml[i] && xml[i] != '<' && dataIndex < MAX_DATA_LENGTH - 1) {
                data[dataIndex++] = xml[i++];
            }
            data[dataIndex] = '\0';
            strncpy(current->data, trimWhitespace(data), MAX_DATA_LENGTH);
        }
    }
    return root;
}

int main() {
    const char* xml = "<greeting>   Hello World!</greeting><farewell>Goodbye!</farewell>";
    
    Node* tree = parseXML(xml);
    printTree(tree, 0);
    freeTree(tree);
    
    return 0;
}