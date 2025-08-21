//GPT-4o-mini DATASET v1.0 Category: Building a XML Parser ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TAG_NAME 100
#define MAX_CONTENT_SIZE 1024

typedef struct XmlNode {
    char tagName[MAX_TAG_NAME];
    char content[MAX_CONTENT_SIZE];
    struct XmlNode* children;
    struct XmlNode* sibling;
} XmlNode;

XmlNode* createNode(const char* tagName, const char* content) {
    XmlNode* node = (XmlNode*)malloc(sizeof(XmlNode));
    if (node == NULL) {
        perror("Failed to allocate memory for XmlNode");
        exit(EXIT_FAILURE);
    }
    
    strncpy(node->tagName, tagName, MAX_TAG_NAME - 1);
    node->tagName[MAX_TAG_NAME - 1] = '\0'; 
    strncpy(node->content, content, MAX_CONTENT_SIZE - 1);
    node->content[MAX_CONTENT_SIZE - 1] = '\0'; 
    node->children = NULL;
    node->sibling = NULL;
    
    return node;
}

void appendChild(XmlNode* parent, XmlNode* child) {
    if (parent->children == NULL) {
        parent->children = child;
    } else {
        XmlNode* current = parent->children;
        while (current->sibling != NULL) {
            current = current->sibling;
        }
        current->sibling = child;
    }
}

void freeXmlNode(XmlNode* node) {
    if (node) {
        freeXmlNode(node->children);
        freeXmlNode(node->sibling);
        free(node);
    }
}

void printXmlNode(XmlNode* node, int indent) {
    for (int i = 0; i < indent; i++)
        printf("  ");
    
    printf("<%s>", node->tagName);
    if (strlen(node->content) > 0) {
        printf("%s", node->content);
    }
    printf("\n");
    
    if (node->children) {
        printXmlNode(node->children, indent + 1);
    }
    
    for (int i = 0; i < indent; i++)
        printf("  ");
    
    printf("</%s>\n", node->tagName);
}

XmlNode* parseXml(const char* xmlContent) {
    const char* pos = xmlContent;
    XmlNode* root = NULL;
    XmlNode* current = NULL;
    
    while (*pos) {
        if (*pos == '<') {
            if (*(pos + 1) != '/') {
                pos++;
                
                char tagName[MAX_TAG_NAME];
                sscanf(pos, "%99[^>]", tagName);
                pos += strlen(tagName) + 1; // Move past the tag name and '>'
                
                XmlNode* newNode = createNode(tagName, "");
                appendChild(current ? current : root, newNode);
                current = newNode;
            } else {
                pos += 2; // Move past "</"
                char tagName[MAX_TAG_NAME];
                sscanf(pos, "%99[^>]", tagName);
                pos += strlen(tagName) + 2; // Move past tag name and '>'
                
                if (current != NULL && strcmp(current->tagName, tagName) == 0) {
                    current = current->sibling; // Move back to parent if applicable
                }
            }
        } else {
            char content[MAX_CONTENT_SIZE];
            sscanf(pos, "%1023[^<]", content);
            pos += strlen(content);
            if (current) {
                strncpy(current->content, content, MAX_CONTENT_SIZE - 1);
                current->content[MAX_CONTENT_SIZE - 1] = '\0'; 
            }
        }
    }

    return root;
}

int main() {
    const char* xmlData = "<root>Hello, <child1>Child 1 content</child1><child2>Child 2 content</child2></root>";
    
    printf("Parsing XML:\n%s\n", xmlData);
    
    XmlNode* xmlTree = parseXml(xmlData);
    
    printf("Parsed XML Structure:\n");
    printXmlNode(xmlTree->children, 0); // Print from the root's children
    
    freeXmlNode(xmlTree);

    return 0;
}