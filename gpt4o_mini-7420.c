//GPT-4o-mini DATASET v1.0 Category: Building a XML Parser ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct XMLNode {
    char *tag;
    char *content;
    struct XMLNode **children;
    int child_count;
} XMLNode;

// Function to create a new XMLNode
XMLNode* create_node(const char *tag, const char *content) {
    XMLNode *node = (XMLNode*)malloc(sizeof(XMLNode));
    node->tag = strdup(tag);
    node->content = strdup(content);
    node->children = NULL;
    node->child_count = 0;
    return node;
}

// Function to free the memory allocated for an XMLNode
void free_node(XMLNode *node) {
    if (node) {
        free(node->tag);
        free(node->content);
        for (int i = 0; i < node->child_count; i++) {
            free_node(node->children[i]);
        }
        free(node->children);
        free(node);
    }
}

// Function to print an XMLNode and its children
void print_node(XMLNode *node, int depth) {
    if (!node) return;
    for (int i = 0; i < depth; i++) {
        printf("\t");
    }
    printf("<%s>%s\n", node->tag, node->content);
    for (int i = 0; i < node->child_count; i++) {
        print_node(node->children[i], depth + 1);
    }
    for (int i = 0; i < depth; i++) {
        printf("\t");
    }
    printf("</%s>\n", node->tag);
}

// Basic XML parser
XMLNode* parse_xml(const char *xml) {
    int capacity = 10; // Initial capacity for the child nodes
    XMLNode *root = NULL;
    XMLNode **stack = (XMLNode**)malloc(capacity * sizeof(XMLNode*));
    int top = -1;

    // Temporary variables to hold tag and content
    char tag[100];
    char content[100];
    int i = 0;
    int len = strlen(xml);

    while (i < len) {
        if (xml[i] == '<') {
            if (xml[i + 1] == '/') { // Closing tag
                i += 2; // move past '</'
                sscanf(&xml[i], "%[^>]", tag);
                i += strlen(tag) + 1; // Move past the tag and '>'
                if (top >= 0) {
                    // Pop the node
                    XMLNode *current = stack[top--];
                    if (!root) {
                        root = current; // This is the root node
                    } else {
                        // Append it as a child to the last node in the stack
                        if (top >= 0) {
                            stack[top]->children = realloc(stack[top]->children, (stack[top]->child_count + 1) * sizeof(XMLNode*));
                            stack[top]->children[stack[top]->child_count++] = current;
                        }
                    }
                }
            } else { // Opening tag
                i++; // move past '<'
                sscanf(&xml[i], "%[^>]", tag);
                i += strlen(tag) + 1; // move past the tag and '>'

                // Create a new node
                XMLNode *new_node = create_node(tag, "");
                // Push this node onto the stack
                if (++top >= capacity) {
                    capacity *= 2;
                    stack = realloc(stack, capacity * sizeof(XMLNode*));
                }
                stack[top] = new_node;
            }
        } else {
            // If we are inside a tag, we collect content
            int j = 0;
            while (i < len && xml[i] != '<') {
                content[j++] = xml[i++];
            }
            content[j] = '\0'; // Null-terminate the content
            if (top >= 0) {
                // Assign content to the current top node
                free(stack[top]->content);
                stack[top]->content = strdup(content);
            }
        }
    }

    free(stack);
    return root;
}

int main() {
    const char *xml_data = "<root>Hello World<child1>Child 1 Content</child1><child2>Child 2 Content</child2></root>";
    XMLNode *xml_tree = parse_xml(xml_data);

    printf("Parsed XML Structure:\n");
    print_node(xml_tree, 0);

    // Free allocated memory
    free_node(xml_tree);
    return 0;
}