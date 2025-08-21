//GPT-4o-mini DATASET v1.0 Category: Building a XML Parser ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TAG_NAME 100
#define MAX_CONTENT 256

typedef struct Node {
    char tag[MAX_TAG_NAME];
    char content[MAX_CONTENT];
    struct Node *next;
    struct Node *child;
} Node;

Node *create_node(const char *tag, const char *content) {
    Node *new_node = (Node *)malloc(sizeof(Node));
    if (!new_node) {
        perror("Failed to allocate memory");
        exit(EXIT_FAILURE);
    }
    strncpy(new_node->tag, tag, MAX_TAG_NAME);
    strncpy(new_node->content, content, MAX_CONTENT);
    new_node->next = NULL;
    new_node->child = NULL;
    return new_node;
}

void free_tree(Node *root) {
    if (!root) return;
    free_tree(root->child);
    free_tree(root->next);
    free(root);
}

void print_tree(Node *root, int level) {
    if (!root) return;
    for (int i = 0; i < level; i++)
        printf("  ");
    printf("<%s>%s</%s>\n", root->tag, root->content[0] ? root->content : "", root->tag);

    print_tree(root->child, level + 1);
    print_tree(root->next, level);
}

Node *parse_xml(const char *xml) {
    Node *root = NULL;
    Node *current = NULL;
    char tag[MAX_TAG_NAME];
    char content[MAX_CONTENT];
    int index = 0;
    int content_index = 0;

    while (*xml) {
        if (*xml == '<') {
            if (content_index > 0) {
                content[content_index] = '\0';
                if (current) {
                    strncpy(current->content, content, MAX_CONTENT);
                }
                content_index = 0;
            }
            xml++; // Skip less-than sign
            int is_closing_tag = (*xml == '/');
            if (is_closing_tag) xml++; // Skip closing slash

            index = 0;
            while (*xml != '>' && *xml && index < MAX_TAG_NAME - 1) {
                tag[index++] = *xml++;
            }
            tag[index] = '\0'; // Null-terminate the tag

            if (*xml == '>') xml++; // Skip greater-than sign

            Node *new_node = create_node(tag, "");
            if (is_closing_tag) {
                // Ignore closing tags for now
                free(new_node);
                continue;
            }

            if (!root) {
                root = new_node; // Set root node
            } else {
                if (current) {
                    if (current->child) {
                        Node *sibling = current->child;
                        while (sibling->next) {
                            sibling = sibling->next;
                        }
                        sibling->next = new_node; // Add as sibling
                    } else {
                        current->child = new_node; // Add as child
                    }
                }
            }
            current = new_node; // Move current to the new node
        } else {
            if (current) {
                while (*xml != '<' && *xml && content_index < MAX_CONTENT - 1) {
                    content[content_index++] = *xml++;
                }
                content[content_index] = '\0'; // Null-terminate content
            }
        }
    }

    return root;
}

int main() {
    const char *xml_data = "<root><child1>Content 1</child1><child2><subchild>Subcontent</subchild></child2></root>";
    
    Node *xml_tree = parse_xml(xml_data);
    
    printf("Parsed XML Structure:\n");
    print_tree(xml_tree, 0);

    free_tree(xml_tree);
    return 0;
}