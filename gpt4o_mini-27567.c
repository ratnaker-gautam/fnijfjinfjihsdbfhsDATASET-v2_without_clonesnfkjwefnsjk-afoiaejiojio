//GPT-4o-mini DATASET v1.0 Category: Building a XML Parser ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {
    char *tag;
    char *content;
    struct Node *next;
    struct Node *child;
} Node;

Node* createNode(const char *tag, const char *content) {
    Node *newNode = (Node *)malloc(sizeof(Node));
    newNode->tag = strdup(tag);
    newNode->content = content ? strdup(content) : NULL;
    newNode->next = NULL;
    newNode->child = NULL;
    return newNode;
}

void freeNode(Node *node) {
    if (node) {
        free(node->tag);
        free(node->content);
        freeNode(node->child);
        freeNode(node->next);
        free(node);
    }
}

void printXML(Node *node, int level) {
    if (node) {
        for (int i = 0; i < level; i++) printf("  ");
        printf("<%s>", node->tag);
        if (node->content) {
            printf("%s", node->content);
        }
        printf("\n");
        printXML(node->child, level + 1);
        for (int i = 0; i < level; i++) printf("  ");
        printf("</%s>\n", node->tag);
        printXML(node->next, level);
    }
}

Node* parseXML(const char *xml) {
    Node *head = NULL, *current = NULL;
    char tag[256], content[256];
    const char *ptr = xml;
    
    while (*ptr) {
        if (*ptr == '<') {
            char *start = ptr + 1;
            char *end = strstr(start, ">");
            if (!end) break;

            strncpy(tag, start, end - start);
            tag[end - start] = '\0';

            if (tag[0] == '/') {
                return head; // end of parsing
            }

            current = createNode(tag, NULL);
            if (!head) head = current;
            else {
                Node *temp = head;
                while (temp->next) temp = temp->next;
                temp->next = current;
            }

            ptr = end + 1;
            if (*ptr != '<') {
                start = ptr;
                end = strstr(start, "<");
                strncpy(content, start, end - start);
                content[end - start] = '\0';
                current->content = strdup(content);
                ptr = end;
            }

            if (*(ptr + 1) == '<' && *(ptr + 2) == '/') {
                ptr = strstr(ptr, "<") + 1; // move to the next
            }
        }
        ptr++;
    }
    return head;
}

int main() {
    const char *xmlData = "<Romance><Act1><Scene1>Two Lovers</Scene1></Act1><Act2><Scene2>Fate Unfolds</Scene2></Act2></Romance>";
    Node *xmlTree = parseXML(xmlData);
    
    printf("The XML in all its glory:\n");
    printXML(xmlTree, 0);
    
    freeNode(xmlTree);
    return 0;
}