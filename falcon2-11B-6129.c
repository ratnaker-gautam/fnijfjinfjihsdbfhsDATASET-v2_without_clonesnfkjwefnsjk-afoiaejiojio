//Falcon2-11B DATASET v1.0 Category: Building a XML Parser ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct node {
    char *tag;
    char *value;
    struct node *next;
} node;

node *head = NULL;

void push(char *tag, char *value) {
    node *new_node = (node *)malloc(sizeof(node));
    new_node->tag = tag;
    new_node->value = value;
    new_node->next = NULL;
    if (head == NULL) {
        head = new_node;
    } else {
        node *current = head;
        while (current->next!= NULL) {
            current = current->next;
        }
        current->next = new_node;
    }
}

void parse_xml(const char *xml) {
    char *token = strtok(xml, "<");
    while (token!= NULL) {
        node *current = head;
        while (current->tag!= NULL && strcmp(current->tag, token)!= 0) {
            current = current->next;
        }
        if (current->tag == NULL) {
            push(token, strtok(NULL, ">"));
        } else {
            printf("Found tag: %s\n", token);
        }
        token = strtok(NULL, "<");
    }
}

int main() {
    const char *xml = "<root><a>1</a><b>2</b></root>";
    parse_xml(xml);
    node *current = head;
    while (current->tag!= NULL) {
        printf("Tag: %s, Value: %s\n", current->tag, current->value);
        current = current->next;
    }
    return 0;
}