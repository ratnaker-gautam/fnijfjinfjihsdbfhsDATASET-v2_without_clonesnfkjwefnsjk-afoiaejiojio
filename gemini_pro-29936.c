//GEMINI-pro DATASET v1.0 Category: Building a XML Parser ; Style: lively
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_TAG_LEN 32
#define MAX_ATTR_LEN 64
#define MAX_ATTR_VALUE_LEN 256
#define MAX_NODE_COUNT 1024

typedef struct {
    char name[MAX_TAG_LEN];
    char attr_name[MAX_ATTR_LEN];
    char attr_value[MAX_ATTR_VALUE_LEN];
    struct node *parent;
    struct node *children;
    struct node *next;
} node;

typedef struct {
    char *buffer;
    int len;
    int pos;
} xml_parser;

node *create_node(char *name) {
    node *n = malloc(sizeof(node));
    memset(n, 0, sizeof(node));
    strcpy(n->name, name);
    return n;
}

node *parse_tag(xml_parser *p) {
    int i = p->pos;

    // Skip leading whitespace
    while (p->buffer[i] == ' ' || p->buffer[i] == '\t' || p->buffer[i] == '\n') i++;

    // Check for end tag
    if (p->buffer[i] == '/') {
        i++;
        while (p->buffer[i] == ' ' || p->buffer[i] == '\t' || p->buffer[i] == '\n') i++;
        char name[MAX_TAG_LEN];
        int j = 0;
        while (p->buffer[i] != '>' && p->buffer[i] != '\0') name[j++] = p->buffer[i++];
        name[j] = '\0';
        node *n = create_node(name);
        p->pos = i;
        return n;
    }

    // Get tag name
    char name[MAX_TAG_LEN];
    int j = 0;
    while (p->buffer[i] != ' ' && p->buffer[i] != '\t' && p->buffer[i] != '\n' && p->buffer[i] != '>' && p->buffer[i] != '\0') name[j++] = p->buffer[i++];
    name[j] = '\0';

    // Create node
    node *n = create_node(name);

    // Parse attributes
    while (p->buffer[i] != '>' && p->buffer[i] != '\0') {
        // Skip leading whitespace
        while (p->buffer[i] == ' ' || p->buffer[i] == '\t' || p->buffer[i] == '\n') i++;

        // Get attribute name
        char attr_name[MAX_ATTR_LEN];
        j = 0;
        while (p->buffer[i] != '=' && p->buffer[i] != ' ' && p->buffer[i] != '\t' && p->buffer[i] != '\n' && p->buffer[i] != '>' && p->buffer[i] != '\0') attr_name[j++] = p->buffer[i++];
        attr_name[j] = '\0';

        // Skip leading whitespace
        while (p->buffer[i] == ' ' || p->buffer[i] == '\t' || p->buffer[i] == '\n') i++;

        // Get attribute value
        char attr_value[MAX_ATTR_VALUE_LEN];
        if (p->buffer[i] == '"') {
            i++;
            j = 0;
            while (p->buffer[i] != '"' && p->buffer[i] != '\0') attr_value[j++] = p->buffer[i++];
            attr_value[j] = '\0';
            i++;
        } else {
            j = 0;
            while (p->buffer[i] != ' ' && p->buffer[i] != '\t' && p->buffer[i] != '\n' && p->buffer[i] != '>' && p->buffer[i] != '\0') attr_value[j++] = p->buffer[i++];
            attr_value[j] = '\0';
        }

        // Set attribute
        strcpy(n->attr_name, attr_name);
        strcpy(n->attr_value, attr_value);
    }

    p->pos = i;
    return n;
}

void parse_xml(char *buffer, int len) {
    xml_parser p;
    p.buffer = buffer;
    p.len = len;
    p.pos = 0;

    node *root = NULL;
    node *current = NULL;

    while (p.pos < p.len) {
        // Parse tag
        node *n = parse_tag(&p);

        // Add node to tree
        if (root == NULL) {
            root = n;
            current = n;
        } else {
            if (current->children == NULL) {
                current->children = n;
            } else {
                node *temp = current->children;
                while (temp->next != NULL) temp = temp->next;
                temp->next = n;
            }
            current = n;
        }
    }

    // Print tree
    print_tree(root, 0);
}

void print_tree(node *n, int level) {
    for (int i = 0; i < level; i++) printf(" ");
    printf("%s", n->name);
    if (strlen(n->attr_name) > 0) printf(" %s=\"%s\"", n->attr_name, n->attr_value);
    printf("\n");
    if (n->children != NULL) print_tree(n->children, level + 1);
}

int main() {
    // Example XML document
    char *xml = "<root><child1 attr1=\"value1\"/><child2><grandchild1/><grandchild2/></child2></root>";

    // Parse XML document
    parse_xml(xml, strlen(xml));

    return 0;
}