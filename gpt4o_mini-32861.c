//GPT-4o-mini DATASET v1.0 Category: Building a XML Parser ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *tagName;
    char *content;
    struct XmlNode *next;
} XmlNode;

void parseXml(const char *xml, XmlNode **root);
void freeXml(XmlNode *node);
void printXml(XmlNode *node, int depth);
char *stripWhitespace(const char *str);

int main() {
    const char *xmlData = 
        "<note>"
        "<to>Tove</to>"
        "<from>Jani</from>"
        "<heading>Reminder</heading>"
        "<body>Don't forget me this weekend!</body>"
        "</note>";

    XmlNode *rootNode = NULL;
    parseXml(xmlData, &rootNode);
  
    printf("Parsed XML:\n");
    printXml(rootNode, 0);
  
    freeXml(rootNode);
    return 0;
}

void parseXml(const char *xml, XmlNode **root) {
    const char *ptr = xml;
    XmlNode *currentNode = NULL;
  
    while (*ptr) {
        if (*ptr == '<') {
            if (*(ptr + 1) != '/') { // Starting a new node
                const char *endTag = strchr(ptr, '>');
                if (endTag) {
                    // Allocate space for the new node
                    XmlNode *newNode = (XmlNode *)malloc(sizeof(XmlNode));
                    newNode->tagName = strndup(ptr + 1, endTag - ptr - 1);
                    newNode->content = NULL;
                    newNode->next = NULL;
                    
                    // Move to content
                    ptr = endTag + 1;
                    // Look for content until closing tag
                    const char *contentStart = ptr;
                    const char *closingTag = strstr(contentStart, newNode->tagName);
                    if (closingTag) {
                        // Get content
                        newNode->content = strndup(contentStart, closingTag - contentStart);
                        // Update ptr to after closing tag
                        ptr = closingTag + strlen(newNode->tagName) + 3; // +3 for "</>"
                    }
                    
                    // Add new node to list
                    newNode->next = *root;
                    *root = newNode;
                }
            } else { // Closing tag
                // Not needed as we handle it in the previous section
            }
        } else {
            ptr++;
        }
    }
}

void freeXml(XmlNode *node) {
    while (node) {
        XmlNode *temp = node;
        node = node->next;
        free(temp->tagName);
        free(temp->content);
        free(temp);
    }
}

void printXml(XmlNode *node, int depth) {
    while (node) {
        for (int i = 0; i < depth; ++i) {
            printf("\t");
        }
        printf("Tag: %s\n", node->tagName);
        if (node->content) {
            for (int i = 0; i < depth + 1; ++i) {
                printf("\t");
            }
            printf("Content: %s\n", stripWhitespace(node->content));
        }
        node = node->next;
    }
}

char *stripWhitespace(const char *str) {
    while (*str && (*str == ' ' || *str == '\n' || *str == '\t')) str++;
    const char *end = str + strlen(str) - 1;
    while (end > str && (*end == ' ' || *end == '\n' || *end == '\t')) end--;
    size_t len = end - str + 1;
    char *result = (char *)malloc(len + 1);
    strncpy(result, str, len);
    result[len] = '\0';
    return result;
}