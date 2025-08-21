//Gemma-7B DATASET v1.0 Category: Building a XML Parser ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct XMLNode {
    char *name;
    struct XMLNode *next;
    struct XMLNode *child;
    void *data;
} XMLNode;

XMLNode *newNode(char *name, void *data) {
    XMLNode *node = (XMLNode *)malloc(sizeof(XMLNode));
    node->name = strdup(name);
    node->data = data;
    node->next = NULL;
    node->child = NULL;
    return node;
}

void parseXML(char *xml) {
    XMLNode *root = newNode("root", NULL);
    XMLNode *current = root;
    char *tag = NULL;
    char *data = NULL;

    for (int i = 0; xml[i] != '\0'; i++) {
        switch (xml[i]) {
            case '<':
                tag = xml + i + 1;
                break;
            case '>':
                data = xml + i + 1;
                newNode(tag, data);
                current->child = newNode(tag, data);
                current = current->child;
                break;
            default:
                break;
        }
    }

    printf("XML data:\n");
    printXML(root);
}

void printXML(XMLNode *node) {
    printf("<%s>", node->name);
    if (node->child) {
        printf(">\n");
        printXML(node->child);
        printf("</%s>\n", node->name);
    } else {
        printf("/>\n");
    }
}

int main() {
    parseXML("<foo><bar>baz</bar></foo>");
    return 0;
}