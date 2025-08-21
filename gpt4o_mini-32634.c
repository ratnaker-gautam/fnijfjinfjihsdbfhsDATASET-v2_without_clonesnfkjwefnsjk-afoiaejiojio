//GPT-4o-mini DATASET v1.0 Category: Building a XML Parser ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TAG_NAME 128
#define MAX_BUFFER 1024

typedef struct XMLNode {
    char tagName[MAX_TAG_NAME];
    char *content;
    struct XMLNode *next;
} XMLNode;

XMLNode* createNode(const char *tagName, const char *content) {
    XMLNode *newNode = (XMLNode *)malloc(sizeof(XMLNode));
    strncpy(newNode->tagName, tagName, MAX_TAG_NAME);
    newNode->content = strdup(content);
    newNode->next = NULL;
    return newNode;
}

void freeNode(XMLNode *node) {
    if (node) {
        free(node->content);
        free(node);
    }
}

void freeXMLNodeList(XMLNode *node) {
    while (node) {
        XMLNode *temp = node;
        node = node->next;
        freeNode(temp);
    }
}

XMLNode* parseXML(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open file");
        return NULL;
    }

    XMLNode *head = NULL;
    XMLNode *tail = NULL;
    char buffer[MAX_BUFFER];
    char currentTag[MAX_TAG_NAME];
    char currentContent[MAX_BUFFER];

    while (fgets(buffer, MAX_BUFFER, file)) {
        char *p = buffer;
        while (*p) {
            if (*p == '<') {
                char *endTag = strchr(p, '>');
                if (endTag) {
                    *endTag = '\0';
                    strncpy(currentTag, p + 1, sizeof(currentTag) - 1);
                    currentTag[sizeof(currentTag) - 1] = '\0'; // Ensure null termination
                    tail = createNode(currentTag, "");
                    if (!head) {
                        head = tail;
                    } else {
                        tail->next = head; // Add to the start for simplicity
                        head = tail;
                    }
                    p = endTag + 1;
                } else {
                    break; // Malformed XML
                }
            } else {
                char *endContent = strchr(p, '<');
                if (endContent) {
                    int length = endContent - p;
                    strncpy(currentContent, p, length);
                    currentContent[length] = '\0';

                    if (tail) {
                        free(tail->content);
                        tail->content = strdup(currentContent); // Update content
                    }
                    p = endContent; // Move to the next tag
                }
            }
        }
    }

    fclose(file);
    return head;
}

void printXMLNodes(XMLNode *node) {
    while (node) {
        printf("Tag: %s, Content: \"%s\"\n", node->tagName, node->content);
        node = node->next;
    }
}

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <xmlfile>\n", argv[0]);
        return EXIT_FAILURE;
    }

    XMLNode *xmlNodes = parseXML(argv[1]);
    if (!xmlNodes) {
        fprintf(stderr, "Failed to parse XML.\n");
        return EXIT_FAILURE;
    }

    printXMLNodes(xmlNodes);
    freeXMLNodeList(xmlNodes);

    return EXIT_SUCCESS;
}