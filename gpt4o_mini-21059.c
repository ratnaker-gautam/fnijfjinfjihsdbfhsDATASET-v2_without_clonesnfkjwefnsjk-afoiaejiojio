//GPT-4o-mini DATASET v1.0 Category: Building a XML Parser ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 1024

typedef enum { TAG_OPEN, TAG_CLOSE, TAG_TEXT, TAG_NONE } TagType;

typedef struct Node {
    char *name;
    char *text;
    struct Node *next;
    struct Node *child;
} Node;

Node* createNode(const char* name, const char* text) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->name = strdup(name);
    newNode->text = text ? strdup(text) : NULL;
    newNode->next = NULL;
    newNode->child = NULL;
    return newNode;
}

void freeNode(Node* node) {
    if (node) {
        free(node->name);
        free(node->text);
        freeNode(node->child);
        freeNode(node->next);
        free(node);
    }
}

TagType identifyTag(char *buffer) {
    if (buffer[0] == '<') {
        return (buffer[1] == '/') ? TAG_CLOSE : TAG_OPEN;
    }
    return TAG_TEXT;
}

void parseXML(FILE *file, Node **root) {
    char buffer[BUFFER_SIZE];
    Node *currentNode = NULL;
    Node *lastNode = NULL;
    
    while (fgets(buffer, BUFFER_SIZE, file)) {
        char *trimmed = strtok(buffer, " \n");

        if (trimmed && trimmed[0] != '\0') {
            TagType type = identifyTag(trimmed);
            if (type == TAG_OPEN) {
                char *tagName = strtok(NULL, " />");
                currentNode = createNode(tagName, NULL);
                if (*root == NULL) {
                    *root = currentNode;
                } else {
                    lastNode->next = currentNode;
                }
                lastNode = currentNode;
            } else if (type == TAG_CLOSE) {
                lastNode = NULL; // Closing tag, return to previous node
            } else if (type == TAG_TEXT) {
                currentNode->text = strdup(trimmed);
            }
        }
    }
}

void printXML(Node* node, int depth) {
    if (node) {
        for (int i = 0; i < depth; i++) printf("  ");
        printf("<%s>", node->name);
        if (node->text) {
            printf("%s", node->text);
        }
        printf("\n");
        printXML(node->child, depth + 1);
        printXML(node->next, depth);
        for (int i = 0; i < depth; i++) printf("  ");
        printf("</%s>\n", node->name);
    }
}

int main() {
    Node* xmlTree = NULL;

    FILE *file = fopen("dream.xml", "r");
    if (!file) {
        fprintf(stderr, "Could not open dream.xml!\n");
        return EXIT_FAILURE;
    }

    parseXML(file, &xmlTree);
    fclose(file);

    printf("The dreamscape of parsed XML:\n");
    printXML(xmlTree, 0);

    freeNode(xmlTree);
    return EXIT_SUCCESS;
}