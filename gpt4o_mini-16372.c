//GPT-4o-mini DATASET v1.0 Category: Building a XML Parser ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct XmlNode {
    char *tag;
    char *content;
    struct XmlNode **children;
    size_t child_count;
} XmlNode;

XmlNode *create_xml_node(const char *tag, const char *content) {
    XmlNode *node = malloc(sizeof(XmlNode));
    if (!node) {
        perror("Failed to allocate memory for XML node");
        exit(EXIT_FAILURE);
    }
    node->tag = strdup(tag);
    node->content = strdup(content);
    node->children = NULL;
    node->child_count = 0;
    return node;
}

void add_child_node(XmlNode *parent, XmlNode *child) {
    parent->children = realloc(parent->children, sizeof(XmlNode*) * (parent->child_count + 1));
    if (!parent->children) {
        perror("Failed to allocate memory for child nodes");
        exit(EXIT_FAILURE);
    }
    parent->children[parent->child_count] = child;
    parent->child_count++;
}

void free_xml_node(XmlNode *node) {
    if (node) {
        free(node->tag);
        free(node->content);
        for (size_t i = 0; i < node->child_count; i++) {
            free_xml_node(node->children[i]);
        }
        free(node->children);
        free(node);
    }
}

void print_xml(XmlNode *node, int depth) {
    if (!node) return;

    for (int i = 0; i < depth; i++) {
        printf("  ");
    }

    printf("<%s>", node->tag);
    if (node->content && strlen(node->content) > 0) {
        printf("%s", node->content);
    }
    printf("\n");

    for (size_t i = 0; i < node->child_count; i++) {
        print_xml(node->children[i], depth + 1);
    }

    for (int i = 0; i < depth; i++) {
        printf("  ");
    }
    printf("</%s>\n", node->tag);
}

XmlNode* parse_xml(const char *xml_input) {
    XmlNode *root = NULL;
    XmlNode *current_node = NULL;
    char tag[128];
    char content[1024];
    int in_tag = 0;
    int in_content = 0;
    size_t curr_content_index = 0;

    const char *parser_position = xml_input;

    while (*parser_position) {
        if (*parser_position == '<') {
            if (*(parser_position + 1) == '/') {
                // closing tag
                curr_content_index = 0;
                while (*parser_position != '>') parser_position++;
                parser_position++; // skip '>'
                if (current_node) {
                    if (!root) {
                        root = current_node;
                    }
                    current_node = NULL; // go back up
                }
            } else {
                // opening tag
                sscanf(parser_position, "<%127[^>]", tag);
                current_node = create_xml_node(tag, "");
                parser_position += strlen(tag) + 1; // move past the tag

                if (root == NULL) {
                    root = current_node; // Set root node
                }
            }
            in_tag = 1; // we are in a tag now
        } else if (*parser_position == '>') {
            in_tag = 0;
            curr_content_index = 0;
            parser_position++; // move past '>'
        } else {
            if (current_node) {
                content[curr_content_index++] = *parser_position;
                content[curr_content_index] = '\0'; // null terminate
                current_node->content = strdup(content);
            }
            parser_position++;
        }
    }
    return root;
}

int main() {
    const char *xml_data = "<root><child>Hello World!</child><child>XML Parsing in C</child></root>";

    XmlNode *xml_tree = parse_xml(xml_data);
    printf("Parsed XML structure:\n");
    print_xml(xml_tree, 0);
    free_xml_node(xml_tree);

    return 0;
}