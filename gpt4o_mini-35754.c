//GPT-4o-mini DATASET v1.0 Category: Building a XML Parser ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER 1024
#define MAX_TAG_NAME 256
#define MAX_TAG_VALUE 768

typedef struct XMLNode {
    char tagName[MAX_TAG_NAME];
    char tagValue[MAX_TAG_VALUE];
    struct XMLNode* next;
    struct XMLNode* child;
} XMLNode;

XMLNode* createNode(const char* name, const char* value) {
    XMLNode* node = (XMLNode*)malloc(sizeof(XMLNode));
    if (node == NULL) {
        perror("Failed to allocate memory for XMLNode");
        exit(EXIT_FAILURE);
    }
    strncpy(node->tagName, name, MAX_TAG_NAME);
    strncpy(node->tagValue, value, MAX_TAG_VALUE);
    node->next = NULL;
    node->child = NULL;
    return node;
}

void freeNode(XMLNode* node) {
    if (node) {
        freeNode(node->next);
        freeNode(node->child);
        free(node);
    }
}

char* getTagContent(const char* buffer, int* index) {
    char* content = (char*)malloc(MAX_TAG_VALUE);
    int j = 0;

    while (buffer[*index] != '<' && buffer[*index] != '\0') {
        content[j++] = buffer[*index];
        (*index)++;
    }
    content[j] = '\0';
    return content;
}

XMLNode* parseXML(const char* buffer) {
    int index = 0;
    XMLNode* root = NULL;
    XMLNode* currentNode = NULL;
    
    while (buffer[index] != '\0') {
        if (buffer[index] == '<') {
            index++;
            if (buffer[index] == '/') {
                while (buffer[index] != '>' && buffer[index] != '\0') {
                    index++;
                }
                index++; // Skip the closing '>'
            } else {
                char tagName[MAX_TAG_NAME];
                int i = 0;

                while (buffer[index] != '>' && buffer[index] != ' ' && buffer[index] != '\0') {
                    tagName[i++] = buffer[index++];
                }
                tagName[i] = '\0';

                XMLNode* newNode = createNode(tagName, "");
                if (!currentNode) {
                    root = newNode;
                } else {
                    newNode->next = currentNode->child;
                    currentNode->child = newNode;
                }
                currentNode = newNode;

                if (buffer[index] == ' ') {
                    while (buffer[index] != '>' && buffer[index] != '\0') {
                        index++;
                    }
                }
                index++; // Skip the closing '>'
                char* content = getTagContent(buffer, &index);
                strncpy(currentNode->tagValue, content, MAX_TAG_VALUE);
                free(content);
            }
        } else {
            index++;
        }
    }
    return root;
}

void printXML(XMLNode* node, int depth) {
    while (node) {
        for (int i = 0; i < depth; i++) {
            printf("  ");
        }
        printf("<%s>%s</%s>\n", node->tagName, node->tagValue, node->tagName);

        if (node->child) {
            printXML(node->child, depth + 1);
        }
        
        node = node->next;
    }
}

int main() {
    const char* sampleXML = 
        "<book><title>Example Book</title><author>John Doe</author><price>19.99</price></book>";

    XMLNode* parsedXML = parseXML(sampleXML);
    printXML(parsedXML, 0);

    freeNode(parsedXML);
    return 0;
}