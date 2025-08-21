//GPT-4o-mini DATASET v1.0 Category: Building a XML Parser ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TAG_LEN 256
#define MAX_VALUE_LEN 1024

typedef struct XmlNode {
    char tag[MAX_TAG_LEN];
    char value[MAX_VALUE_LEN];
    struct XmlNode *next;
    struct XmlNode *child;
} XmlNode;

XmlNode* create_node(const char* tag, const char* value) {
    XmlNode* new_node = (XmlNode*)malloc(sizeof(XmlNode));
    if (new_node == NULL) {
        perror("Failed to allocate memory for new XmlNode");
        exit(EXIT_FAILURE);
    }
    strncpy(new_node->tag, tag, MAX_TAG_LEN);
    strncpy(new_node->value, value, MAX_VALUE_LEN);
    new_node->next = NULL;
    new_node->child = NULL;
    return new_node;
}

void free_node(XmlNode* node) {
    if (node) {
        free_node(node->child);
        free_node(node->next);
        free(node);
    }
}

void parse_xml(const char* xml_data, XmlNode** root) {
    const char* start_tag;
    const char* end_tag;
    const char* value_start;
    const char* value_end;
    
    char tag[MAX_TAG_LEN];
    char value[MAX_VALUE_LEN];

    const char* current = xml_data;

    while ((start_tag = strchr(current, '<')) != NULL) {
        current = start_tag + 1;

        if (*current == '/') {
            return;
        }

        end_tag = strchr(current, '>');
        if (end_tag == NULL) {
            fprintf(stderr, "Malformed XML: missing closing tag\n");
            return;
        }

        size_t tag_length = end_tag - current;
        strncpy(tag, current, tag_length);
        tag[tag_length] = '\0';

        current = end_tag + 1;

        value_start = strchr(current, '<');
        if (value_start == NULL) {
            fprintf(stderr, "Malformed XML: missing opening tag\n");
            return;
        }

        size_t value_length = value_start - current;
        strncpy(value, current, value_length);
        value[value_length] = '\0';

        XmlNode* new_node = create_node(tag, value);

        if (*root == NULL) {
            *root = new_node;
        } else {
            XmlNode* temp = *root;
            while (temp->next != NULL) {
                temp = temp->next;
            }
            temp->next = new_node;
        }

        current = value_start;
    }
}

void print_xml(XmlNode* root, int depth) {
    if (root) {
        for (int i = 0; i < depth; i++) {
            printf("  ");
        }
        printf("<%s>%s</%s>\n", root->tag, root->value, root->tag);
        print_xml(root->child, depth + 1);
        print_xml(root->next, depth);
    }
}

int main() {
    const char* xml_input = "<note> <to>Tove</to> <from>Jani</from> <heading>Reminder</heading> <body>Don't forget me this weekend!</body> </note>";

    XmlNode* root = NULL;

    parse_xml(xml_input, &root);

    printf("Parsed XML Nodes:\n");
    print_xml(root, 0);

    free_node(root);
    return 0;
}