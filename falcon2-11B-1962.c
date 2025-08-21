//Falcon2-11B DATASET v1.0 Category: Building a XML Parser ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct tag_node {
    char* name;
    char* value;
    struct tag_node* next;
} node;

typedef struct tag_list {
    node* head;
    node* tail;
} tag_list;

void parse_xml(FILE* file, tag_list* tags) {
    char line[256];
    while (fgets(line, sizeof(line), file)) {
        if (strncmp(line, "<", 1) == 0) {
            parse_tag(line, tags);
        } else if (strncmp(line, "</", 2) == 0) {
            parse_end_tag(line, tags);
        }
    }
}

void parse_tag(char* line, tag_list* tags) {
    char* name = strtok(line, " ");
    char* value = strtok(NULL, " ");
    node* new_node = malloc(sizeof(node));
    new_node->name = strdup(name);
    new_node->value = strdup(value);
    new_node->next = NULL;
    if (tags->head == NULL) {
        tags->head = new_node;
        tags->tail = new_node;
    } else {
        tags->tail->next = new_node;
        tags->tail = new_node;
    }
}

void parse_end_tag(char* line, tag_list* tags) {
    char* name = strtok(line, " ");
    node* current = tags->head;
    while (current!= NULL && strcmp(current->name, name)!= 0) {
        current = current->next;
    }
    if (current == NULL) {
        printf("End tag %s not found\n", name);
    } else {
        node* temp = current->next;
        free(current->name);
        free(current->value);
        free(current);
        current->next = temp;
        tags->tail = current;
    }
}

void print_tags(tag_list* tags) {
    node* current = tags->head;
    while (current!= NULL) {
        printf("Name: %s, Value: %s\n", current->name, current->value);
        current = current->next;
    }
}

int main() {
    FILE* file = fopen("example.xml", "r");
    if (file == NULL) {
        printf("Error opening file\n");
        return 1;
    }
    tag_list tags;
    tags.head = NULL;
    tags.tail = NULL;
    parse_xml(file, &tags);
    print_tags(&tags);
    fclose(file);
    return 0;
}