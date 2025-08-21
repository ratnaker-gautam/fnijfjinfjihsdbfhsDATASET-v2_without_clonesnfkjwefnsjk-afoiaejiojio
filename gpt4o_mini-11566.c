//GPT-4o-mini DATASET v1.0 Category: Building a XML Parser ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODE_NAME 100
#define MAX_NODE_CONTENT 256
#define MAX_CHILDREN 10

typedef struct Node {
    char name[MAX_NODE_NAME];
    char content[MAX_NODE_CONTENT];
    struct Node *children[MAX_CHILDREN];
    int num_children;
} Node;

Node* createNode(const char *name, const char *content) {
    Node *newNode = (Node*)malloc(sizeof(Node));
    if (!newNode) {
        perror("Failed to allocate memory for Node");
        exit(EXIT_FAILURE);
    }
    strncpy(newNode->name, name, MAX_NODE_NAME);
    strncpy(newNode->content, content ? content : "", MAX_NODE_CONTENT);
    newNode->num_children = 0;
    return newNode;
}

void addChild(Node *parent, Node *child) {
    if (parent->num_children < MAX_CHILDREN) {
        parent->children[parent->num_children++] = child;
    } else {
        fprintf(stderr, "Max children limit reached for node: %s\n", parent->name);
    }
}

void freeNode(Node *node) {
    if (!node) return;
    for (int i = 0; i < node->num_children; i++) {
        freeNode(node->children[i]);
    }
    free(node);
}

void printNode(Node *node, int depth) {
    if (!node) return;
    for (int i = 0; i < depth; i++) {
        printf("  ");
    }
    printf("<%s>%s</%s>\n", node->name, node->content, node->name);
    for (int i = 0; i < node->num_children; i++) {
        printNode(node->children[i], depth + 1);
    }
}

Node* parseXML(const char *xml) {
    Node *root = NULL;
    Node *currentNode = NULL;

    char nodeName[MAX_NODE_NAME];
    char nodeContent[MAX_NODE_CONTENT];
    int inNode = 0;
    int inContent = 0;

    const char *ptr = xml;
    while (*ptr) {
        if (*ptr == '<') { // start of a new node
            if (inNode) {
                // Should not reach here if XML is well-formed, handle edge case
                fprintf(stderr, "Unexpected start of new node while parsing\n");
                return NULL;
            }
            ptr++; // skip past '<'
            char *end = strchr(ptr, '>');
            if (!end) {
                fprintf(stderr, "Malformed XML: missing closing bracket\n");
                return NULL;
            }
            strncpy(nodeName, ptr, end - ptr);
            nodeName[end - ptr] = '\0';
            inNode = 1;
            ptr = end + 1;

            // Create a new node 
            if (currentNode == NULL) {
                root = createNode(nodeName, "");
                currentNode = root;
            } else {
                Node *newNode = createNode(nodeName, "");
                addChild(currentNode, newNode);
                currentNode = newNode;
            }
        } else if (*ptr == '/') { // end of a node
            if (!inNode) {
                fprintf(stderr, "Unexpected end of node encountered\n");
                return NULL;
            }
            ptr++; // skip past '/'
            char *end = strchr(ptr, '>');
            if (!end) {
                fprintf(stderr, "Malformed XML: missing closing bracket\n");
                return NULL;
            }
            ptr = end + 1;
            inNode = 0;
            currentNode = currentNode; // move up the tree (not implemented)
        } else {
            // Read content
            if (inNode) {
                if (!inContent) {
                    strncpy(nodeContent, ptr, MAX_NODE_CONTENT);
                    nodeContent[MAX_NODE_CONTENT - 1] = '\0';
                    inContent = 1;
                }
            }
            ptr++;
        }
    }

    return root;
}

int main() {
    const char *xmlData = "<root><child>Hello</child><child>World</child></root>";
    
    Node *xmlTree = parseXML(xmlData);
    
    if (xmlTree) {
        printf("Parsed XML Structure:\n");
        printNode(xmlTree, 0);
        freeNode(xmlTree);
    }

    return 0;
}