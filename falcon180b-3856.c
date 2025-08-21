//Falcon-180B DATASET v1.0 Category: Building a XML Parser ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TAG_LENGTH 100
#define MAX_VALUE_LENGTH 200
#define MAX_ATTRIBUTES 10

typedef struct tag_attribute {
    char name[MAX_TAG_LENGTH];
    char value[MAX_VALUE_LENGTH];
} TagAttribute;

typedef struct xml_tag {
    char name[MAX_TAG_LENGTH];
    TagAttribute attributes[MAX_ATTRIBUTES];
    int num_attributes;
    char *value;
    struct xml_tag *next;
} XMLElement;

XMLElement *parse_xml(char *xml_string) {
    XMLElement *root = NULL;
    XMLElement *current = NULL;
    char *token;
    char *temp;
    int i;

    token = strtok(xml_string, "<");
    while (token!= NULL) {
        current = (XMLElement *)malloc(sizeof(XMLElement));
        strcpy(current->name, token);
        current->num_attributes = 0;
        temp = strtok(NULL, " ");
        while (temp!= NULL && current->num_attributes < MAX_ATTRIBUTES) {
            strcpy(current->attributes[current->num_attributes].name, temp);
            temp = strtok(NULL, " ");
            if (temp == NULL) {
                break;
            }
            strcpy(current->attributes[current->num_attributes].value, temp);
            current->num_attributes++;
        }
        if (root == NULL) {
            root = current;
        } else {
            current->next = root->next;
            root->next = current;
        }
        token = strtok(NULL, ">");
        if (token == NULL) {
            break;
        }
        temp = strtok(token, "<");
        if (temp == NULL) {
            break;
        }
    }

    return root;
}

void print_xml(XMLElement *root) {
    XMLElement *current = root;

    while (current!= NULL) {
        printf("<%s", current->name);
        for (int i = 0; i < current->num_attributes; i++) {
            printf(" %s=\"%s\"", current->attributes[i].name, current->attributes[i].value);
        }
        if (current->value!= NULL) {
            printf(">%s</%s>", current->value, current->name);
        } else {
            printf("/>");
        }
        current = current->next;
    }
}

int main() {
    char xml_string[] = "<root name=\"John\" age=\"30\">"
                        "<child name=\"Jane\" age=\"5\">"
                        "<grandchild name=\"Alice\" age=\"2\">"
                        "</grandchild>"
                        "</child>"
                        "</root>";

    XMLElement *root = parse_xml(xml_string);
    print_xml(root);

    return 0;
}