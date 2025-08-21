//GPT-4o-mini DATASET v1.0 Category: Building a XML Parser ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODE_SIZE 256
#define MAX_CHILDREN 10

typedef struct XMLNode {
    char tag[MAX_NODE_SIZE];
    char value[MAX_NODE_SIZE];
    struct XMLNode *children[MAX_CHILDREN];
    int child_count;
} XMLNode;

XMLNode* create_node(const char* tag, const char* value) {
    XMLNode* node = (XMLNode*)malloc(sizeof(XMLNode));
    if (node == NULL) {
        fprintf(stderr, "Memory allocation failed for a new XMLNode.\n");
        exit(EXIT_FAILURE);
    }
    strncpy(node->tag, tag, MAX_NODE_SIZE);
    strncpy(node->value, value, MAX_NODE_SIZE);
    node->child_count = 0;
    return node;
}

void add_child(XMLNode* parent, XMLNode* child) {
    if (parent->child_count < MAX_CHILDREN) {
        parent->children[parent->child_count++] = child;
    } else {
        fprintf(stderr, "Max children limit reached for node: %s\n", parent->tag);
    }
}

void free_node(XMLNode* node) {
    for (int i = 0; i < node->child_count; i++) {
        free_node(node->children[i]);
    }
    free(node);
}

XMLNode* parse_xml(const char* xml_data) {
    XMLNode* root = create_node("root", "");
    XMLNode* current = root;
    char tag[MAX_NODE_SIZE];
    char value[MAX_NODE_SIZE];
    int i = 0;

    while (*xml_data) {
        if (*xml_data == '<') {
            if (*(xml_data + 1) == '/') {
                // Closing tag
                xml_data += strcspn(xml_data, ">") + 1;
                current = current->children[current->child_count - 1]; // Go back to parent
            } else {
                // Opening tag
                xml_data++;
                sscanf(xml_data, "%s", tag);
                xml_data += strlen(tag) + 1; // Move past the tag

                // Read until the closing > or self-closing
                if (strchr(xml_data, '>')) {
                    sscanf(xml_data, "%[^<]", value);
                    xml_data += strlen(value) + 1; // Move past the value
                    XMLNode* new_node = create_node(tag, value);
                    add_child(current, new_node);
                    current = new_node; // Current node is now the new node
                }
            }
        } else {
            xml_data++;
        }
    }

    return root;
}

void print_xml(XMLNode* node, int depth) {
    for (int i = 0; i < depth; i++) {
        printf("\t");
    }
    printf("<%s>%s</%s>\n", node->tag, node->value, node->tag);
    for (int i = 0; i < node->child_count; i++) {
        print_xml(node->children[i], depth + 1);
    }
}

void futuristic_xml_parser_demo() {
    const char* xml_data = "<universe><galaxy>Milky Way</galaxy><planet>Earth</planet><life>Humans</life></universe>";
    
    printf("Parsing the following XML data:\n%s\n", xml_data);
    
    XMLNode* root = parse_xml(xml_data);
    printf("\nParsed XML structure:\n");
    print_xml(root, 0);
    
    free_node(root);
}

int main() {
    futuristic_xml_parser_demo();
    return 0;
}