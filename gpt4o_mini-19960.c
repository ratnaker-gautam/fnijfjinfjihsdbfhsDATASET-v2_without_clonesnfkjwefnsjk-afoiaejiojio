//GPT-4o-mini DATASET v1.0 Category: Building a XML Parser ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TAG_NAME_LENGTH 50
#define MAX_TAG_VALUE_LENGTH 200
#define MAX_XML_LENGTH 1024

typedef struct XMLNode {
    char tagName[MAX_TAG_NAME_LENGTH];
    char tagValue[MAX_TAG_VALUE_LENGTH];
    struct XMLNode* next;
    struct XMLNode* child;
} XMLNode;

XMLNode* createNode(const char* tagName, const char* tagValue) {
    XMLNode* newNode = (XMLNode*)malloc(sizeof(XMLNode));
    if (newNode == NULL) {
        perror("Failed to allocate memory for new XML node");
        exit(EXIT_FAILURE);
    }
    strncpy(newNode->tagName, tagName, MAX_TAG_NAME_LENGTH);
    strncpy(newNode->tagValue, tagValue, MAX_TAG_VALUE_LENGTH);
    newNode->next = NULL;
    newNode->child = NULL;
    return newNode;
}

void freeXMLTree(XMLNode* root) {
    if (root == NULL) return;

    freeXMLTree(root->child);
    freeXMLTree(root->next);
    free(root);
}

XMLNode* parseXML(const char* xml) {
    XMLNode* root = NULL;
    XMLNode** current = &root;
    char tagName[MAX_TAG_NAME_LENGTH];
    char tagValue[MAX_TAG_VALUE_LENGTH];
    int i = 0, len = strlen(xml), valueStarted = 0;

    while (i < len) {
        if (xml[i] == '<') {
            if (xml[i + 1] == '/') { // End tag
                i += 2; // skip "</"
                while (xml[i] != '>') {
                    i++;
                }
                i++; // Skip '>'
                current = &(*current)->next; 
            } else { // Start tag
                i++; // Skip '<'
                int j = 0;
                while (xml[i] != '>') {
                    tagName[j++] = xml[i++];
                }
                tagName[j] = '\0';
                i++; // Skip '>'
                valueStarted = 1; // Start reading value
            }
        } else if (valueStarted) {
            int j = 0;
            while (xml[i] != '<') {
                tagValue[j++] = xml[i++];
            }
            tagValue[j] = '\0';
            valueStarted = 0;

            *current = createNode(tagName, tagValue);
            current = &(*current)->child; // Move to next child
        }
        
        i++; // Move to next character
    }
    
    return root;
}

void printXML(XMLNode* root, int depth) {
    if (root == NULL) return;

    for (int i = 0; i < depth; i++) {
        printf("  ");
    }
    printf("<%s>%s</%s>\n", root->tagName, root->tagValue, root->tagName);
    
    if (root->child) {
        printXML(root->child, depth + 1);
    }
    if (root->next) {
        printXML(root->next, depth);
    }
}

int main() {
    const char* xmlData = "<book><title>Learn C</title><author>OpenAI</author></book>";
    
    XMLNode* parsedXML = parseXML(xmlData);
    
    printf("Parsed XML structure:\n");
    printXML(parsedXML, 0);
    
    freeXMLTree(parsedXML);
    
    return 0;
}