//GPT-4o-mini DATASET v1.0 Category: Building a XML Parser ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_TAG_LENGTH 256
#define MAX_VALUE_LENGTH 1024
#define MAX_XML_LENGTH 8192

typedef struct XMLNode {
    char tag[MAX_TAG_LENGTH];
    char value[MAX_VALUE_LENGTH];
    struct XMLNode* next;
    struct XMLNode* child;
} XMLNode;

XMLNode* create_node(const char* tag, const char* value) {
    XMLNode* node = (XMLNode*)malloc(sizeof(XMLNode));
    if (node) {
        strncpy(node->tag, tag, MAX_TAG_LENGTH);
        strncpy(node->value, value ? value : "", MAX_VALUE_LENGTH);
        node->next = NULL;
        node->child = NULL;
    }
    return node;
}

void free_tree(XMLNode* root) {
    if (root) {
        free_tree(root->child);
        free_tree(root->next);
        free(root);
    }
}

bool parse_xml(const char* xml, XMLNode** root) {
    char tag[MAX_TAG_LENGTH];
    char value[MAX_VALUE_LENGTH];
    const char* pos = xml;
    XMLNode* current = NULL;
    XMLNode* last = NULL;
    
    while (*pos) {
        if (*pos == '<') {
            if (*(pos + 1) == '/') { // Closing tag
                pos += strstr(pos, ">") - pos + 1; // Skip to end of closing tag
            } else { // Opening tag
                // Find tag name
                int tag_len = 0;
                pos++; // Skip '<'
                while (*pos && *pos != '>' && *pos != ' ') {
                    tag[tag_len++] = *pos++;
                }
                tag[tag_len] = '\0'; // Null terminate tag name
                
                // Find value
                int value_len = 0;
                while (*pos && *pos != '<') {
                    value[value_len++] = *pos++;
                }
                value[value_len] = '\0'; // Null terminate value
                
                XMLNode* new_node = create_node(tag, value);
                
                if (!new_node) {
                    return false; // Memory allocation failed
                }
                
                if (!current) {
                    *root = new_node; // Set the root node
                } else if (last) {
                    last->next = new_node; // Link to last node's next
                }
                
                // Manage the current node and last node pointers
                current = new_node;
                last = new_node;

                pos++; // Skip '>'
            }
        } else {
            pos++;
        }
    }
    return true;
}

void print_xml(XMLNode* root, int depth) {
    if (!root) return;
    for (int i = 0; i < depth; i++) {
        printf("  ");
    }
    printf("<%s>%s</%s>\n", root->tag, root->value[0] ? root->value : " ", root->tag);
    print_xml(root->child, depth + 1);
    print_xml(root->next, depth);
}

int main() {
    const char* example_xml = "<note><to>Tove</to><from>Jani</from><heading>Reminder</heading><body>Don't forget me this weekend!</body></note>";
    XMLNode* xml_tree = NULL;

    if (parse_xml(example_xml, &xml_tree)) {
        printf("Parsed XML Structure:\n");
        print_xml(xml_tree, 0);
    } else {
        fprintf(stderr, "Failed to parse XML\n");
    }

    free_tree(xml_tree);
    return 0;
}