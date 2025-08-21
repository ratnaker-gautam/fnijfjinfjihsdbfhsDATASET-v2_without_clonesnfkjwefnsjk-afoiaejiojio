//Gemma-7B DATASET v1.0 Category: Building a XML Parser ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

typedef struct XML_Node {
    char *data;
    struct XML_Node *next;
} XML_Node;

XML_Node *parse_xml(char *xml_data) {
    XML_Node *head = NULL;
    XML_Node *current_node = NULL;

    // Allocate memory for the first node
    if (head == NULL) {
        head = (XML_Node *)malloc(sizeof(XML_Node));
        current_node = head;
    }

    // Parse the XML data
    char *token = strtok(xml_data, "<");
    while (token) {
        // Extract the node name
        char *node_name = strtok(token, ">");
        node_name = strchr(node_name, "/") + 1;

        // Allocate memory for the node data
        current_node->data = (char *)malloc(MAX_BUFFER_SIZE);
        current_node->next = NULL;

        // Copy the node data
        strncpy(current_node->data, token, MAX_BUFFER_SIZE - 1);

        // Move to the next node
        current_node = current_node->next;
        token = strtok(NULL, "<");
    }

    return head;
}

int main() {
    char xml_data[] = "<root><foo>bar</foo><bar>baz</bar></root>";
    XML_Node *head = parse_xml(xml_data);

    // Print the XML data
    XML_Node *current_node = head;
    while (current_node) {
        printf("Node name: %s\n", current_node->data);
        current_node = current_node->next;
    }

    return 0;
}