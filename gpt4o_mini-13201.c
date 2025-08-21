//GPT-4o-mini DATASET v1.0 Category: Building a XML Parser ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TAG_NAME 64
#define MAX_BUFFER 1024

typedef struct XMLNode {
    char tag[MAX_TAG_NAME];
    char value[MAX_BUFFER];
    struct XMLNode* next;
    struct XMLNode* child;
} XMLNode;

XMLNode* createNode(const char* tag, const char* value) {
    XMLNode* newNode = (XMLNode*)malloc(sizeof(XMLNode));
    strncpy(newNode->tag, tag, MAX_TAG_NAME);
    strncpy(newNode->value, value, MAX_BUFFER);
    newNode->next = NULL;
    newNode->child = NULL;
    return newNode;
}

void addChild(XMLNode* parent, XMLNode* child) {
    if (parent->child == NULL) {
        parent->child = child;
    } else {
        XMLNode* temp = parent->child;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = child;
    }
}

void freeXMLNode(XMLNode* node) {
    if (node == NULL) return;
    freeXMLNode(node->child);
    freeXMLNode(node->next);
    free(node);
}

void printXMLNode(XMLNode* node, int level) {
    if (node == NULL) return;
    
    for (int i = 0; i < level; i++) {
        printf("  ");
    }
    printf("<%s>", node->tag);
    if (strlen(node->value) > 0) {
        printf("%s", node->value);
    }
    printf("\n");
    
    printXMLNode(node->child, level + 1);
    
    for (int i = 0; i < level; i++) {
        printf("  ");
    }
    printf("</%s>\n", node->tag);
    
    printXMLNode(node->next, level);
}

char* trimWhitespace(char* str) {
    char* end;
    while (isspace((unsigned char)*str)) str++;
    if (*str == 0) return str;
    end = str + strlen(str) - 1;
    while (end > str && isspace((unsigned char)*end)) end--;
    *(end + 1) = 0;
    return str;
}

XMLNode* parseXML(const char* xmlString) {
    XMLNode* root = NULL;
    XMLNode* currentNode = NULL;
    char tag[MAX_TAG_NAME];
    char value[MAX_BUFFER];
    const char* ptr = xmlString;

    while (*ptr) {
        if (*ptr == '<') {
            if (*(ptr + 1) == '/') {
                // End tag
                ptr = strchr(ptr, '>') + 1;
                if (currentNode != NULL) {
                    currentNode = currentNode->next;
                }
            } else {
                // Start tag
                ptr++;
                int i = 0;
                while (*ptr != '>' && *ptr != ' ' && *ptr != '/') {
                    tag[i++] = *ptr;
                    ptr++;
                }
                tag[i] = '\0';
                
                ptr = strchr(ptr, '>') + 1;
                strcpy(value, "");
                
                // Check for immediately closed tag
                if (*(ptr - 1) != '/') {
                    int vIndex = 0;
                    while (*ptr != '<' && (ptr - xmlString) < MAX_BUFFER) {
                        value[vIndex++] = *ptr;
                        ptr++;
                    }
                    value[vIndex] = '\0';
                }

                // Create and link node
                XMLNode* newNode = createNode(trimWhitespace(tag), trimWhitespace(value));
                if (root == NULL) {
                    root = newNode;
                    currentNode = newNode;
                } else {
                    addChild(currentNode, newNode);
                    currentNode = newNode;
                }
            }
        } else {
            ptr++;
        }
    }
    
    return root;
}

int main() {
    const char* xmlData = "<note>"
                          "<to>Tove</to>"
                          "<from>Jani</from>"
                          "<heading>Reminder</heading>"
                          "<body>Don't forget me this weekend!</body>"
                          "</note>";

    XMLNode* xmlRoot = parseXML(xmlData);
    printf("Parsed XML structure:\n");
    printXMLNode(xmlRoot, 0);
    
    freeXMLNode(xmlRoot);
    return 0;
}