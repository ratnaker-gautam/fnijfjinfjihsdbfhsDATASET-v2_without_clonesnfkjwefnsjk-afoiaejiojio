//GPT-4o-mini DATASET v1.0 Category: Building a XML Parser ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TAG_NAME 256
#define MAX_VALUE_LENGTH 512

typedef struct XmlNode {
    char tag[MAX_TAG_NAME];
    char value[MAX_VALUE_LENGTH];
    struct XmlNode *next;
    struct XmlNode *child;
} XmlNode;

void free_xml(XmlNode *node) {
    if (node) {
        free_xml(node->child);
        free_xml(node->next);
        free(node);
    }
}

XmlNode *create_node(const char *tag, const char *value) {
    XmlNode *new_node = (XmlNode *)malloc(sizeof(XmlNode));
    if (!new_node) {
        fprintf(stderr, "Memory allocation failed!\n");
        exit(EXIT_FAILURE);
    }
    strncpy(new_node->tag, tag, MAX_TAG_NAME);
    strncpy(new_node->value, value, MAX_VALUE_LENGTH);
    new_node->next = NULL;
    new_node->child = NULL;
    return new_node;
}

void append_child(XmlNode *parent, XmlNode *child) {
    if (!parent->child) {
        parent->child = child;
    } else {
        XmlNode *current = parent->child;
        while (current->next) {
            current = current->next;
        }
        current->next = child;
    }
}

int parse_xml(const char *xml, XmlNode **root) {
    const char *tag_start, *tag_end;
    const char *value_start, *value_end;
    int in_tag = 0, in_value = 0;
    char current_tag[MAX_TAG_NAME] = {0};
    
    while (*xml) {
        // Detecting opening tag
        if (*xml == '<') {
            if (*(xml + 1) != '/') {
                tag_start = xml + 1;
                tag_end = strchr(tag_start, '>');
                if (!tag_end) return -1; 
                
                strncpy(current_tag, tag_start, tag_end - tag_start);
                current_tag[tag_end - tag_start] = '\0';
                
                // Create a new node and change to the next position
                XmlNode *new_node = create_node(current_tag, "");
                if (*root == NULL) {
                    *root = new_node;
                } else {
                    append_child(*root, new_node);
                }
                xml = tag_end + 1;
                in_tag = 1;
            }
        } 
        // Detecting closing tag
        else if (*xml == '<' && *(xml + 1) == '/') {
            in_tag = 0;
            xml += strlen(current_tag) + 3; // Skip closing tag
        } 
        // Detecting values
        else {
            if (in_tag) {
                value_start = xml;
                value_end = strchr(value_start, '<');
                if (!value_end) return -1; 
                
                if (*root) {
                    strncpy((*root)->value, value_start, value_end - value_start);
                    (*root)->value[value_end - value_start] = '\0';
                }
                xml = value_end;
                in_value = 1;
            }
        }
        
        if (in_value) {
            in_value = 0;
        }
        
        xml++;
    }
    return 0;
}

void print_xml(XmlNode *node, int depth) {
    if (!node) return;
    for (int i = 0; i < depth; i++) {
        printf("  ");
    }
    printf("<%s>%s</%s>\n", node->tag, node->value, node->tag);
    print_xml(node->child, depth + 1);
    print_xml(node->next, depth);
}

int main(int argc, char *argv[]) {
    const char *xml_input = "<cyberpunk><neon>Bright lights</neon><hackers><hacker>Ghost</hacker><hacker>Blade</hacker></hackers></cyberpunk>";
    
    XmlNode *root = NULL;
    
    if (parse_xml(xml_input, &root) < 0) {
        fprintf(stderr, "Failed to parse XML.\n");
        return EXIT_FAILURE;
    }
    
    printf("Parsed XML Structure:\n");
    print_xml(root, 0);
    
    free_xml(root);
    return EXIT_SUCCESS;
}