//Falcon2-11B DATASET v1.0 Category: Building a XML Parser ; Style: mind-bending
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct node {
    char* data;
    struct node* next;
} node;

node* create_node(char* data) {
    node* new_node = (node*) malloc(sizeof(node));
    new_node->data = data;
    new_node->next = NULL;
    return new_node;
}

node* append_to_list(node* head, node* new_node) {
    if (head == NULL) {
        head = new_node;
        return head;
    }
    node* current = head;
    while (current->next!= NULL) {
        current = current->next;
    }
    current->next = new_node;
    return head;
}

void free_list(node* head) {
    while (head!= NULL) {
        node* temp = head;
        head = head->next;
        free(temp);
    }
}

void xml_parser(char* xml) {
    char* token = strtok(xml, " \t\n\r\n\r\n\r\n\r\n");
    while (token!= NULL) {
        if (strcmp(token, "<") == 0) {
            node* head = create_node("<");
            node* current = head;
            while (token!= NULL) {
                if (strcmp(token, ">") == 0) {
                    current->next = create_node(">");
                    current = current->next;
                    token = strtok(NULL, " \t\n\r\n\r\n\r\n\r\n\r\n\r\n\r\n");
                    continue;
                }
                if (strcmp(token, "/") == 0) {
                    current->next = create_node("/");
                    current = current->next;
                    token = strtok(NULL, " \t\n\r\n\r\n\r\n\r\n\r\n\r\n\r\n\r\n");
                    continue;
                }
                if (strcmp(token, "?") == 0) {
                    current->next = create_node("?");
                    current = current->next;
                    token = strtok(NULL, " \t\n\r\n\r\n\r\n\r\n\r\n\r\n\r\n\r\n");
                    continue;
                }
                current->next = create_node(token);
                current = current->next;
                token = strtok(NULL, " \t\n\r\n\r\n\r\n\r\n\r\n\r\n\r\n\r\n");
            }
            node* end_tag = create_node("<");
            current = head;
            while (current->data!= NULL) {
                current = current->next;
            }
            current->next = end_tag;
            node* end_node = create_node(">");
            current = head;
            while (current->next!= NULL) {
                current = current->next;
            }
            current->next = end_node;
        }
        token = strtok(NULL, " \t\n\r\n\r\n\r\n\r\n\r\n\r\n\r\n\r\n");
    }
}

int main() {
    char xml[] = "<book>"
        "<title>The Great Gatsby</title>"
        "<author>F. Scott Fitzgerald</author>"
        "<year>1925</year>"
        "<isbn>978-3-16-148410-0</isbn>"
        "<price>$9.99</price>"
        "</book>";
    xml_parser(xml);
    printf("%s", "XML Parser");
    return 0;
}