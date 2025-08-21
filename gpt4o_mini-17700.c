//GPT-4o-mini DATASET v1.0 Category: Building a XML Parser ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_XML_SIZE 1024
#define MAX_TAG_SIZE 128

typedef struct XMLNode {
    char tag[MAX_TAG_SIZE];
    char value[MAX_XML_SIZE];
    struct XMLNode *next;
    struct XMLNode *child;
} XMLNode;

void trim_whitespace(char *str) {
    char *end;
    while (*str == ' ') str++;
    if (*str == 0) return;
    end = str + strlen(str) - 1;
    while (end > str && (*end == ' ' || *end == '\n')) end--;
    *(end + 1) = 0;
}

XMLNode* create_node(const char *tag, const char *value) {
    XMLNode *node = (XMLNode *)malloc(sizeof(XMLNode));
    strncpy(node->tag, tag, MAX_TAG_SIZE);
    strncpy(node->value, value, MAX_XML_SIZE);
    node->next = NULL;
    node->child = NULL;
    return node;
}

void add_child(XMLNode *parent, XMLNode *child) {
    child->next = parent->child;
    parent->child = child;
}

void free_xml(XMLNode *node) {
    if (!node) return;
    free_xml(node->child);
    free_xml(node->next);
    free(node);
}

void print_xml(XMLNode *node, int indent) {
    if (!node) return;
    for (int i = 0; i < indent; i++) printf("  ");
    printf("<%s>%s</%s>\n", node->tag, node->value, node->tag);
    print_xml(node->child, indent + 1);
    print_xml(node->next, indent);
}

XMLNode* parse_xml(const char *xml) {
    int i = 0, length = strlen(xml);
    XMLNode *root = NULL, *current = NULL;
    char tag[MAX_TAG_SIZE], value[MAX_XML_SIZE];
    int parsing_tag = 0, value_mode = 0;

    while (i < length) {
        // Skip whitespace
        while (i < length && (xml[i] == ' ' || xml[i] == '\n' || xml[i] == '\t')) i++;
        
        // Check for the start of a tag
        if (xml[i] == '<') {
            // If we are already parsing a tag, we must be closing the previous one
            if (current && parsing_tag) {
                tag[0] = '\0'; // Reset tag
                parsing_tag = 0;  
            } else {
                // Read the tag
                i++;
                int tag_index = 0;
                while (i < length && xml[i] != '>') {
                    tag[tag_index++] = xml[i++];
                }
                tag[tag_index] = '\0'; // Close the string
                
                // Check for closing tag
                if (tag[0] == '/') {
                    if (current) current = NULL; // Close current node
                    i++; // Skip the '>'
                    continue;
                }
                
                // Create a new node and make it the current node
                XMLNode *node = create_node(tag, "");
                if (!root) root = node; // First node is root
                if (current) add_child(current, node);
                current = node;
                parsing_tag = 1;
                i++; // Skip the '>'
                continue;
            }
        }
        
        // Read the value part
        if (current && parsing_tag) {
            int value_index = 0;
            while (i < length && xml[i] != '<') {
                value[value_index++] = xml[i++];
            }
            value[value_index] = '\0'; // Close the string
            trim_whitespace(value);
            strncpy(current->value, value, MAX_XML_SIZE);
            parsing_tag = 0; // Finished reading value
        }
    }
    return root;
}

int main() {
    const char *xml_data =
        "<book>\n"
        "  <title>XML Parsing in C</title>\n"
        "  <author>Author Name</author>\n"
        "  <publisher>Sample Publisher</publisher>\n"
        "</book>\n";

    XMLNode *xml_tree = parse_xml(xml_data);
    printf("Parsed XML:\n");
    print_xml(xml_tree, 0);
    
    free_xml(xml_tree);
    return 0;
}