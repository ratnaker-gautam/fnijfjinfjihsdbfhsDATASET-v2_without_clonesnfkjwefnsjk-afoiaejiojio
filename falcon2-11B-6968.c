//Falcon2-11B DATASET v1.0 Category: Building a XML Parser ; Style: synchronous
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

/* XML node structure */
typedef struct xml_node {
    char *name;
    char *value;
    struct xml_node *child;
    struct xml_node *next;
} xml_node;

/* Create a new XML node */
xml_node *xml_node_new(char *name, char *value, xml_node *child, xml_node *next) {
    xml_node *node = (xml_node *)malloc(sizeof(xml_node));
    node->name = strdup(name);
    node->value = strdup(value);
    node->child = child;
    node->next = next;
    return node;
}

/* Print an XML node and all its child nodes */
void xml_node_print(xml_node *node) {
    if (node == NULL)
        return;
    printf("<%s ", node->name);
    if (node->value!= NULL)
        printf("value=\"%s\"", node->value);
    printf(">\n");
    for (xml_node *child = node->child; child!= NULL; child = child->next)
        xml_node_print(child);
    printf("</%s>\n", node->name);
}

/* Free an XML node and all its child nodes */
void xml_node_free(xml_node *node) {
    if (node == NULL)
        return;
    xml_node_free(node->child);
    free(node->name);
    free(node->value);
    free(node);
}

/* Parse an XML document and build the XML tree */
void xml_parser(char *doc) {
    xml_node *root = NULL;
    xml_node *node = NULL;
    char *token = strtok(doc, " \t\n");

    /* Process the root element */
    while (token!= NULL) {
        if (strcmp(token, "<") == 0) {
            node = xml_node_new(token, NULL, NULL, NULL);
            if (root == NULL)
                root = node;
            else
                node->next = root;
            root = node;
        } else if (strcmp(token, ">") == 0) {
            xml_node_free(root);
            root = NULL;
            token = strtok(NULL, " \t\n");
        } else {
            token = strtok(NULL, " \t\n");
            continue;
        }
        token = strtok(NULL, " \t\n");
    }

    /* Process child nodes */
    while (root!= NULL) {
        node = root;
        root = root->next;
        if (node->name[0] == '/') {
            token = strtok(NULL, " \t\n");
            while (token!= NULL) {
                if (strcmp(token, "<") == 0) {
                    node->child = xml_node_new(token, NULL, NULL, NULL);
                    node->next = NULL;
                    token = strtok(NULL, " \t\n");
                } else if (strcmp(token, ">") == 0) {
                    xml_node_free(node->child);
                    node->child = NULL;
                    token = strtok(NULL, " \t\n");
                } else if (strcmp(token, "<") == 0) {
                    token = strtok(NULL, " \t\n");
                    continue;
                }
                token = strtok(NULL, " \t\n");
                if (token == NULL)
                    break;
            }
        } else {
            while (token!= NULL) {
                if (strcmp(token, "<") == 0) {
                    token = strtok(NULL, " \t\n");
                    node->child = xml_node_new(token, NULL, NULL, NULL);
                    node->next = NULL;
                    token = strtok(NULL, " \t\n");
                } else if (strcmp(token, ">") == 0) {
                    xml_node_free(node->child);
                    node->child = NULL;
                    token = strtok(NULL, " \t\n");
                } else if (strcmp(token, "<") == 0) {
                    token = strtok(NULL, " \t\n");
                    continue;
                }
                token = strtok(NULL, " \t\n");
                if (token == NULL)
                    break;
            }
        }
        xml_node_print(node);
    }
}

int main() {
    char *doc = "<root><child>value1</child><child>value2</child><child>value3</child></root>";
    xml_parser(doc);
    return 0;
}