//GPT-4o-mini DATASET v1.0 Category: Building a XML Parser ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct XmlNode {
    char *tag;
    char *content;
    struct XmlNode **children;
    int child_count;
} XmlNode;

XmlNode* create_node(const char *tag, const char *content) {
    XmlNode *node = (XmlNode *)malloc(sizeof(XmlNode));
    node->tag = malloc(strlen(tag) + 1);
    strcpy(node->tag, tag);

    if (content) {
        node->content = malloc(strlen(content) + 1);
        strcpy(node->content, content);
    } else {
        node->content = NULL;
    }

    node->children = NULL;
    node->child_count = 0;

    return node;
}

void add_child(XmlNode *parent, XmlNode *child) {
    parent->child_count++;
    parent->children = realloc(parent->children, sizeof(XmlNode*) * parent->child_count);
    parent->children[parent->child_count - 1] = child;
}

void free_node(XmlNode *node) {
    if (node != NULL) {
        free(node->tag);
        if (node->content) {
            free(node->content);
        }
        for (int i = 0; i < node->child_count; i++) {
            free_node(node->children[i]);
        }
        free(node->children);
        free(node);
    }
}

void print_node(XmlNode *node, int level) {
    for (int i = 0; i < level; i++) {
        printf("    ");
    }
    printf("<%s>", node->tag);
    if (node->content) {
        printf("%s", node->content);
    }
    printf("\n");

    for (int i = 0; i < node->child_count; i++) {
        print_node(node->children[i], level + 1);
    }

    for (int i = 0; i < level; i++) {
        printf("    ");
    }
    printf("</%s>\n", node->tag);
}

char* trim_whitespace(char *str) {
    char *end;
    while (isspace((unsigned char)*str)) str++;
    if (*str == 0) return str;
    end = str + strlen(str) - 1;
    while (end > str && isspace((unsigned char)*end)) end--;
    *(end + 1) = 0;
    return str;
}

XmlNode* parse_xml(const char *xml) {
    XmlNode *root = NULL;
    XmlNode *current_node = NULL;
    char *tag = NULL;
    char *content = NULL;
    char *buffer = strdup(xml);
    char *ptr = buffer;
    char *tag_start, *tag_end;

    while ((tag_start = strchr(ptr, '<'))) {
        if (current_node && strncmp(tag_start + 1, "/", 1) != 0) {
            tag_end = strchr(tag_start, '>');
            if (tag_end) {
                *tag_end = '\0';
                content = trim_whitespace(tag_end + 1);
                tag = trim_whitespace(tag_start + 1);
                XmlNode *new_node = create_node(tag, content);
                add_child(current_node, new_node);
                current_node = new_node;
                ptr = tag_end + 1;
            }
        } else if (current_node && strncmp(tag_start + 1, "/", 1) == 0) {
            tag_end = strchr(tag_start, '>');
            if (tag_end) {
                *tag_end = '\0';
                current_node = NULL; // Pop the node
                ptr = tag_end + 1;
            }
        } else {
            tag_end = strchr(tag_start, '>');
            if (tag_end) {
                *tag_end = '\0';
                tag = trim_whitespace(tag_start + 1);
                root = create_node(tag, NULL);
                current_node = root;
                ptr = tag_end + 1;
            }
        }
    }
    
    free(buffer);
    return root;
}

int main() {
    const char *xml_input = 
        "<root>\n"
        "    <child1>Content1</child1>\n"
        "    <child2>\n"
        "        <subchild1>Subcontent1</subchild1>\n"
        "        <subchild2>Subcontent2</subchild2>\n"
        "    </child2>\n"
        "</root>";

    XmlNode *xml_document = parse_xml(xml_input);
    print_node(xml_document, 0);
    free_node(xml_document);

    return 0;
}