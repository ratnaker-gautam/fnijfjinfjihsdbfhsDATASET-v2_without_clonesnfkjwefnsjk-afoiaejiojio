//GPT-4o-mini DATASET v1.0 Category: Building a XML Parser ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_TAG_LENGTH 128

typedef struct XmlNode {
    char tag[MAX_TAG_LENGTH];
    char *content;
    struct XmlNode **children;
    int children_count;
} XmlNode;

XmlNode *create_node(const char *tag) {
    XmlNode *node = (XmlNode *)malloc(sizeof(XmlNode));
    if (node == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    strncpy(node->tag, tag, MAX_TAG_LENGTH);
    node->content = NULL;
    node->children = NULL;
    node->children_count = 0;
    return node;
}

void free_node(XmlNode *node) {
    if (node) {
        for (int i = 0; i < node->children_count; i++) {
            free_node(node->children[i]);
        }
        free(node->children);
        free(node->content);
        free(node);
    }
}

void print_node(XmlNode *node, int depth) {
    if (!node) return;
    
    for (int i = 0; i < depth; i++) {
        printf("    ");
    }
    printf("<%s>", node->tag);
    if (node->content) {
        printf("%s", node->content);
    }
    printf("\n");

    for (int i = 0; i < node->children_count; i++) {
        print_node(node->children[i], depth + 1);
    }

    for (int i = 0; i < depth; i++) {
        printf("    ");
    }
    printf("</%s>\n", node->tag);
}

int parse_xml(const char *filename, XmlNode **root) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Unable to open file %s\n", filename);
        return -1;
    }

    char line[MAX_LINE_LENGTH];
    XmlNode *current_node = NULL; // Keeps track of the current node
    XmlNode *stack[MAX_LINE_LENGTH]; // Stack for node traversal
    int stack_top = -1;

    while (fgets(line, sizeof(line), file)) {
        char *start_tag = strchr(line, '<');
        if (start_tag) {
            char *end_tag = strchr(start_tag, '>');
            if (end_tag) {
                int tag_length = end_tag - start_tag - 1;
                char tag[MAX_TAG_LENGTH];
                strncpy(tag, start_tag + 1, tag_length);
                tag[tag_length] = '\0';

                if (tag[0] != '/') { // Opening tag
                    XmlNode *new_node = create_node(tag);
                    if (current_node) { // Not a root node
                        current_node->children = realloc(current_node->children, (current_node->children_count + 1) * sizeof(XmlNode *));
                        current_node->children[current_node->children_count] = new_node;
                        current_node->children_count++;
                    } else {
                        *root = new_node; // Set root
                    }
                    stack[++stack_top] = new_node; // Push new node to stack
                    current_node = new_node; // Move current node pointer to new
                } else { // Closing tag
                    current_node = stack[--stack_top]; // Pop from stack to go back
                }

                if (end_tag[1] != '<') { // If there's content after tag
                    current_node->content = malloc(strlen(end_tag + 1) + 1);
                    strcpy(current_node->content, end_tag + 1);
                }
            }
        }
    }

    fclose(file);
    return 0;
}

int main(void) {
    const char *filename = "example.xml";
    XmlNode *root = NULL;

    if (parse_xml(filename, &root) == 0) {
        printf("Parsed XML structure:\n");
        print_node(root, 0);
    }

    free_node(root);
    return 0;
}