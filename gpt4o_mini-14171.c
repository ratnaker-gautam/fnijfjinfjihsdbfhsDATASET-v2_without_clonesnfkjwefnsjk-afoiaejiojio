//GPT-4o-mini DATASET v1.0 Category: Building a XML Parser ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {
    char *tag;
    char *content;
    struct Node **children;
    int child_count;
} Node;

Node *create_node(const char *tag, const char *content) {
    Node *node = (Node *) malloc(sizeof(Node));
    node->tag = strdup(tag);
    node->content = strdup(content);
    node->children = NULL;
    node->child_count = 0;
    return node;
}

void add_child(Node *parent, Node *child) {
    parent->child_count++;
    parent->children = (Node **) realloc(parent->children, parent->child_count * sizeof(Node *));
    parent->children[parent->child_count - 1] = child;
}

void free_node(Node *node) {
    if (!node) return;
    free(node->tag);
    free(node->content);
    for (int i = 0; i < node->child_count; i++) {
        free_node(node->children[i]);
    }
    free(node->children);
    free(node);
}

void print_node(Node *node, int depth) {
    for (int i = 0; i < depth; i++) printf("  ");
    printf("<%s>", node->tag);
    if (node->content && strlen(node->content) > 0) {
        printf(" %s ", node->content);
    }
    printf("\n");
    for (int i = 0; i < node->child_count; i++) {
        print_node(node->children[i], depth + 1);
    }
    for (int i = 0; i < depth; i++) printf("  ");
    printf("<%s/>\n", node->tag);
}

Node *parse_xml(const char *xml) {
    char *xml_copy = strdup(xml);
    char *tag_start = strchr(xml_copy, '<');
    if (!tag_start) return NULL;

    char *tag_end = strchr(tag_start, '>');
    if (!tag_end) {
        free(xml_copy);
        return NULL;
    }
    
    size_t tag_length = tag_end - tag_start - 1;
    char *tag = (char *) malloc(tag_length + 1);
    strncpy(tag, tag_start + 1, tag_length);
    tag[tag_length] = '\0';

    char *content_start = tag_end + 1;
    char *content_end = strstr(content_start, tag_start);
    if (content_end) {
        *content_end = '\0';
    }

    Node *node = create_node(tag, content_start);
    free(tag);
    free(xml_copy);
    return node;
}

int main() {
    printf("In the realm of surreal dreams, a whimsical XML parser awakens...\n");
    const char *xml_input = "<dream><thought>What is reality?</thought><vision>Colors collide in the minds of shadows.</vision></dream>";

    Node *root_node = parse_xml(xml_input);
    if (!root_node) {
        printf("The parser has foraged through the void, yet found nothing...\n");
        return EXIT_FAILURE;
    }

    printf("Behold, the parsed tree of ethereal existence:\n");
    print_node(root_node, 0);
    free_node(root_node);
    return EXIT_SUCCESS;
}