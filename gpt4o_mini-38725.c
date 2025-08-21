//GPT-4o-mini DATASET v1.0 Category: Building a XML Parser ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TAG_NAME 100
#define MAX_CONTENT 256

typedef struct XmlNode {
    char tag[MAX_TAG_NAME];
    char content[MAX_CONTENT];
    struct XmlNode* next;
} XmlNode;

XmlNode* create_node(const char* tag, const char* content) {
    XmlNode* node = (XmlNode*)malloc(sizeof(XmlNode));
    if (node == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    strncpy(node->tag, tag, MAX_TAG_NAME);
    strncpy(node->content, content, MAX_CONTENT);
    node->next = NULL;
    return node;
}

void free_nodes(XmlNode* head) {
    while (head) {
        XmlNode* temp = head;
        head = head->next;
        free(temp);
    }
}

void parse_xml(const char* xml_string) {
    const char* curr = xml_string;
    const char* tag_start;
    const char* tag_end;
    const char* content_start;
    XmlNode* head = NULL;
    XmlNode* tail = NULL;

    while ((tag_start = strchr(curr, '<'))) {
        tag_end = strchr(tag_start, '>');
        if (!tag_end) break; // No closing tag found

        // Extract tag name
        char tag[MAX_TAG_NAME] = {0};
        int tag_length = tag_end - tag_start - 1; // Exclude '<' and '>'
        strncpy(tag, tag_start + 1, tag_length);
        tag[tag_length] = '\0';

        // Find corresponding closing tag for this opening tag
        content_start = tag_end + 1;
        const char* closing_tag = strstr(content_start, "</");
        if (!closing_tag || strncmp(closing_tag + 2, tag, tag_length) != 0) break;

        // Extract content which is between the opening and closing tags
        char content[MAX_CONTENT] = {0};
        int content_length = closing_tag - content_start;
        strncpy(content, content_start, content_length);
        content[content_length] = '\0';

        // Create a new node and append it to the list
        XmlNode* new_node = create_node(tag, content);
        if (head == NULL) {
            head = new_node;
            tail = new_node;
        } else {
            tail->next = new_node;
            tail = new_node;
        }

        // Move current position to just after the closing tag
        curr = closing_tag + strlen(tag) + 3; // Length of "</tag>"
    }

    // Print parsed XML nodes
    XmlNode* node = head;
    while (node) {
        printf("Tag: %s, Content: '%s'\n", node->tag, node->content);
        node = node->next;
    }

    // Free allocated nodes
    free_nodes(head);
}

int main() {
    const char* xml_data = 
        "<note>"
        "<to>Tove</to>"
        "<from>Jani</from>"
        "<heading>Reminder</heading>"
        "<body>Don't forget me this weekend!</body>"
        "</note>";

    printf("Parsing the following XML data:\n%s\n\n", xml_data);
    
    parse_xml(xml_data);
    
    return 0;
}