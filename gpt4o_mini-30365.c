//GPT-4o-mini DATASET v1.0 Category: Building a XML Parser ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TAG_NAME 128
#define MAX_TAG_CONTENT 512

typedef struct XmlNode {
    char tag[MAX_TAG_NAME];
    char content[MAX_TAG_CONTENT];
    struct XmlNode *next;
    struct XmlNode *child;
} XmlNode;

XmlNode* create_node(const char *tag, const char *content) {
    XmlNode *node = (XmlNode *)malloc(sizeof(XmlNode));
    if (node) {
        strncpy(node->tag, tag, MAX_TAG_NAME);
        strncpy(node->content, content, MAX_TAG_CONTENT);
        node->next = NULL;
        node->child = NULL;
    }
    return node;
}

void free_xml_node(XmlNode *node) {
    if (node) {
        free_xml_node(node->child);
        free_xml_node(node->next);
        free(node);
    }
}

void parse_tag(const char *xml, int *index, XmlNode **current) {
    char tag[MAX_TAG_NAME];
    char content[MAX_TAG_CONTENT];
    int i = 0;

    // Skip '<'
    (*index)++;
    
    // Read tag name
    while (xml[*index] != '>' && xml[*index] != ' ' && xml[*index] != '\0') {
        tag[i++] = xml[*index];
        (*index)++;
    }
    tag[i] = '\0';

    // If it's a closing tag, then return
    if (tag[0] == '/') {
        return;
    }

    // Skip spaces
    while (xml[*index] == ' ') (*index)++;

    // Check for content
    if (xml[*index] != '<') {
        i = 0;
        while (xml[*index] != '<' && xml[*index] != '\0') {
            content[i++] = xml[*index];
            (*index)++;
        }
        content[i] = '\0';
    } else {
        content[0] = '\0';
    }

    // Create the new node
    XmlNode *node = create_node(tag, content);
    if (*current == NULL) {
        *current = node; // First element
    } else {
        XmlNode *last = *current;
        while (last->next) {
            last = last->next; // Move to the last node
        }
        last->next = node; // Append new node
    }

    // Parse for children
    while (xml[*index] != '\0') {
        if (xml[*index] == '<') {
            if (xml[*index + 1] == '/') {
                (*index) += strlen(tag) + 2; // Skip closing tag
                break; // End of this node
            } else {
                parse_tag(xml, index, &node->child); // Recursively parse
            }
        } else {
            (*index)++;
        }
    }
}

XmlNode* parse_xml(const char *xml) {
    int index = 0;
    XmlNode *head = NULL;
    while (xml[index] != '\0') {
        if (xml[index] == '<') {
            parse_tag(xml, &index, &head);
        } else {
            index++;
        }
    }
    return head;
}

void print_xml(XmlNode *node, int depth) {
    if (node == NULL) return;

    for (int i = 0; i < depth; i++) printf("\t");
    printf("<%s>", node->tag);
    if (strlen(node->content) > 0) {
        printf("%s", node->content);
    }
    printf("\n");
    
    print_xml(node->child, depth + 1);
    for (int i = 0; i < depth; i++) printf("\t");
    printf("</%s>\n", node->tag);
    
    print_xml(node->next, depth);
}

int main() {
    const char *xml_data = "<book><title>XML Parsing in C</title><author>OpenAI</author><year>2023</year></book>";
    XmlNode *root = parse_xml(xml_data);
    
    printf("Parsed XML Structure:\n");
    print_xml(root, 0);
    
    free_xml_node(root); // Clean up
    return 0;
}