//GPT-4o-mini DATASET v1.0 Category: Building a XML Parser ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TAG_LENGTH 100
#define MAX_XML_SIZE 1024

typedef struct XmlNode {
    char tag[MAX_TAG_LENGTH];
    char content[MAX_XML_SIZE];
    struct XmlNode *next;
} XmlNode;

XmlNode* createNode(const char *tag, const char *content) {
    XmlNode *node = (XmlNode *)malloc(sizeof(XmlNode));
    if (!node) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    strncpy(node->tag, tag, MAX_TAG_LENGTH - 1);
    node->tag[MAX_TAG_LENGTH - 1] = '\0'; 
    strncpy(node->content, content, MAX_XML_SIZE - 1);
    node->content[MAX_XML_SIZE - 1] = '\0'; 
    node->next = NULL;
    return node;
}

void freeNode(XmlNode *node) {
    if (node) {
        free(node);
    }
}

void freeXml(XmlNode *head) {
    XmlNode *current = head;
    while (current) {
        XmlNode *next = current->next;
        freeNode(current);
        current = next;
    }
}

XmlNode* parseXml(const char *xmlStr) {
    XmlNode *head = NULL, *tail = NULL;
    char tag[MAX_TAG_LENGTH] = {0};
    char content[MAX_XML_SIZE] = {0};
    int inTag = 0;
    int contentIndex = 0;
    int i = 0, tagIndex = 0;

    while (xmlStr[i] != '\0') {
        if (xmlStr[i] == '<') {
            if (contentIndex > 0) {
                content[contentIndex] = '\0';
                XmlNode *newNode = createNode(tag, content);
                if (!head) {
                    head = newNode;
                } else {
                    tail->next = newNode;
                }
                tail = newNode;
                memset(content, 0, sizeof(content));
                contentIndex = 0;
            }
            tagIndex = 0;
            inTag = 1;
            i++; // skip '<'
            while (xmlStr[i] != '>' && xmlStr[i] != '\0') {
                if (tagIndex < MAX_TAG_LENGTH - 1) {
                    tag[tagIndex++] = xmlStr[i];
                }
                i++;
            }
            tag[tagIndex] = '\0'; // Null terminate the tag
            inTag = 0;
        } else {
            if (contentIndex < MAX_XML_SIZE - 1) {
                content[contentIndex++] = xmlStr[i];
            }
        }
        i++;
    }

    if (contentIndex > 0) {
        content[contentIndex] = '\0';
        XmlNode *newNode = createNode(tag, content);
        if (!head) {
            head = newNode;
        } else {
            tail->next = newNode;
        }
    }

    return head;
}

void printXml(XmlNode *head) {
    XmlNode *current = head;
    while (current) {
        printf("Tag: %s, Content: %s\n", current->tag, current->content);
        current = current->next;
    }
}

int main() {
    const char *xmlData = "<note><to>Tove</to><from>Jani</from><heading>Reminder</heading><body>Don't forget me this weekend!</body></note>";
    
    XmlNode *xmlList = parseXml(xmlData);
    printXml(xmlList);
    
    freeXml(xmlList);
    return 0;
}