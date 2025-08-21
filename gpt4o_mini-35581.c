//GPT-4o-mini DATASET v1.0 Category: Building a XML Parser ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct XMLNode {
    char *tag_name;
    char *content;
    struct XMLNode **children;
    int child_count;
} XMLNode;

XMLNode* create_node(const char *tag_name, const char *content) {
    XMLNode *node = (XMLNode *)malloc(sizeof(XMLNode));
    node->tag_name = strdup(tag_name);
    node->content = strdup(content);
    node->children = NULL;
    node->child_count = 0;
    return node;
}

void add_child(XMLNode *parent, XMLNode *child) {
    parent->child_count++;
    parent->children = (XMLNode **)realloc(parent->children, sizeof(XMLNode *) * parent->child_count);
    parent->children[parent->child_count - 1] = child;
}

void free_node(XMLNode *node) {
    if (node) {
        free(node->tag_name);
        free(node->content);
        for (int i = 0; i < node->child_count; i++) {
            free_node(node->children[i]);
        }
        free(node->children);
        free(node);
    }
}

void parse_xml(char *xml, XMLNode **root) {
    char tag_name[64];
    char content[256];
    char *pos = xml;

    while (*pos) {
        // Skip white spaces
        while (*pos && isspace(*pos)) {
            pos++;
        }

        if (*pos == '<') {
            // Found a tag
            pos++;
            char *end_tag = strchr(pos, '>');
            if (end_tag) {
                int tag_length = end_tag - pos;
                snprintf(tag_name, tag_length + 1, "%s", pos);
                tag_name[tag_length] = '\0';

                pos = end_tag + 1;

                // Now look for content until the next opening tag
                char *content_start = pos;
                while (*pos && *pos != '<') {
                    pos++;
                }
                int content_length = pos - content_start;
                snprintf(content, content_length + 1, "%s", content_start);
                content[content_length] = '\0';

                // Create a new node
                XMLNode *new_node = create_node(tag_name, content);
                if (*root == NULL) {
                    *root = new_node; // Set the root if it is NULL
                } else {
                    add_child(*root, new_node); // Add to the existing tree
                }

                // Expect the closing tag
                while (*pos && *pos != '<') {
                    pos++;
                }
                if (*pos == '<') {
                    pos++; // move past the '<'
                    // Skip the '/'
                    pos++;
                }
            }
        } else {
            pos++;
        }
    }
}

void print_xml(XMLNode *node, int depth) {
    if (node) {
        for (int i = 0; i < depth; i++) {
            printf("  ");
        }
        printf("<%s>\n", node->tag_name);
        if (strlen(node->content) > 0) {
            for (int i = 0; i < depth + 1; i++) {
                printf("  ");
            }
            printf("%s\n", node->content);
        }
        for (int i = 0; i < node->child_count; i++) {
            print_xml(node->children[i], depth + 1);
        }
        for (int i = 0; i < depth; i++) {
            printf("  ");
        }
        printf("</%s>\n", node->tag_name);
    }
}

int main() {
    char *xml_data = "<greeting>Hello, <name>World</name>!</greeting>";
    XMLNode *root = NULL;

    parse_xml(xml_data, &root);
    printf("Parsed XML Structure:\n");
    print_xml(root, 0);

    free_node(root); // Free allocated memory for XML tree
    return 0;
}