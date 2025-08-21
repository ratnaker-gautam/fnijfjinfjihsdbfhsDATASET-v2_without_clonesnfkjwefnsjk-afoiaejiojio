//GPT-4o-mini DATASET v1.0 Category: Building a XML Parser ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct XmlNode {
    char *tag;
    char *content;
    struct XmlNode **children;
    size_t child_count;
} XmlNode;

XmlNode* create_node(const char *tag, const char *content) {
    XmlNode *node = (XmlNode *)malloc(sizeof(XmlNode));
    node->tag = strdup(tag);
    node->content = strdup(content);
    node->children = NULL;
    node->child_count = 0;
    return node;
}

void add_child(XmlNode *parent, XmlNode *child) {
    parent->children = (XmlNode **)realloc(parent->children, sizeof(XmlNode *) * (parent->child_count + 1));
    parent->children[parent->child_count] = child;
    parent->child_count++;
}

void free_node(XmlNode *node) {
    if(node) {
        free(node->tag);
        free(node->content);
        for(size_t i = 0; i < node->child_count; i++) {
            free_node(node->children[i]);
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
    printf("<%s>\n", node->tag);
    
    for (int i = 0; i < depth + 1; i++) {
        printf("  ");
    }
    printf("%s\n", node->content);
    
    for (size_t i = 0; i < node->child_count; i++) {
        print_xml(node->children[i], depth + 1);
    }

    for (int i = 0; i < depth; i++) {
        printf("  ");
    }
    printf("</%s>\n", node->tag);
}

char* get_next_tag(char **xml_str) {
    char *start = strchr(*xml_str, '<');
    if (!start) return NULL;

    char *end = strchr(start, '>');
    if (!end) return NULL;

    size_t tag_length = end - start + 1;
    char *tag = (char *)malloc(tag_length + 1);
    strncpy(tag, start, tag_length);
    tag[tag_length] = '\0';
    
    *xml_str = end + 1;  // Move past the tag
    return tag;
}

XmlNode* parse_xml(char *xml_str) {
    XmlNode *root = NULL;
    XmlNode *current = NULL;
    char *tag;

    while ((tag = get_next_tag(&xml_str)) != NULL) {
        if (tag[1] != '/') {  // Opening tag
            char *tag_name = strtok(tag + 1, " >");
            current = create_node(tag_name, "");
            if (!root) root = current;  // Set root node
            else add_child(root, current);  // Add child to root or previous child

        } else {  // Closing tag
            current = NULL;  // Not currently tracking a node
        }
        free(tag);
    }
    return root;
}

int main() {
    char xml[] = "<root><child1>Hello</child1><child2><subchild>World</subchild></child2></root>";
    XmlNode *parsed_xml = parse_xml(xml);
    
    printf("Parsed XML Tree:\n");
    print_xml(parsed_xml, 0);

    free_node(parsed_xml);
    return 0;
}