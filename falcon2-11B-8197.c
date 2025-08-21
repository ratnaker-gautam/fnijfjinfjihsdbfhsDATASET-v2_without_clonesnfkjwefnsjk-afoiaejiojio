//Falcon2-11B DATASET v1.0 Category: Building a XML Parser ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>

#define MAX_LINE_LEN 1024
#define MAX_NAME_LEN 256
#define MAX_VAL_LEN 1024

typedef struct node {
    char name[MAX_NAME_LEN];
    char value[MAX_VAL_LEN];
    struct node *next;
} node;

typedef struct {
    node *head;
    node *tail;
} node_list;

void parse_xml(const char *xml, node_list *list) {
    char line[MAX_LINE_LEN];
    char *name, *value;
    char *token;
    int name_len, value_len;
    bool is_name, is_value;
    node *node = NULL;
    node_list *tmp_list = NULL;

    strcpy(line, xml);
    while (line[0]!= '\0') {
        name = strtok(line, " \t\n\r");
        name_len = strlen(name);
        if (name_len > MAX_NAME_LEN) {
            name[MAX_NAME_LEN] = '\0';
        }
        value = strtok(NULL, " \t\n\r");
        value_len = strlen(value);
        if (value_len > MAX_VAL_LEN) {
            value[MAX_VAL_LEN] = '\0';
        }
        is_name = (name[0] == '<');
        is_value = (value[0] == '>');

        if (is_name && is_value) {
            token = strtok(NULL, " \t\n\r");
            if (strcmp(token, "/") == 0) {
                tmp_list = list;
                list = tmp_list->head;
                tmp_list->head = node;
                tmp_list->tail = node;
                node->name[0] = '\0';
                node->value[0] = '\0';
                node->next = NULL;
            } else {
                node = malloc(sizeof(node));
                if (node == NULL) {
                    printf("Memory allocation failed\n");
                    return;
                }
                strcpy(node->name, name);
                strcpy(node->value, value);
                node->next = NULL;
                if (tmp_list->head == NULL) {
                    tmp_list->head = node;
                    tmp_list->tail = node;
                } else {
                    tmp_list->tail->next = node;
                    tmp_list->tail = node;
                }
            }
        }
        line[0] = '\0';
    }
}

int main() {
    const char *xml = "<root><name>John</name><age>30</age></root>";
    node_list list;
    list.head = NULL;
    list.tail = NULL;

    parse_xml(xml, &list);

    node *node = list.head;
    while (node!= NULL) {
        printf("Name: %s, Value: %s\n", node->name, node->value);
        node = node->next;
    }

    return 0;
}