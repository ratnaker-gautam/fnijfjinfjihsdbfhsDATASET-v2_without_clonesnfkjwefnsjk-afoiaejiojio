//GEMINI-pro DATASET v1.0 Category: Resume Parsing System ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct node {
    char *key;
    char *value;
    struct node *next;
} node;

typedef struct resume {
    char *name;
    char *email;
    char *phone;
    char *address;
    char *skills;
    char *experience;
    char *education;
} resume;

node *parse_resume(char *filename)
{
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        return NULL;
    }
    char buffer[1024];
    node *head = NULL;
    node *tail = NULL;
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        char *key = strtok(buffer, ":");
        char *value = strtok(NULL, "\n");
        if (key == NULL || value == NULL) {
            continue;
        }
        node *new_node = malloc(sizeof(node));
        new_node->key = strdup(key);
        new_node->value = strdup(value);
        new_node->next = NULL;
        if (head == NULL) {
            head = new_node;
            tail = new_node;
        } else {
            tail->next = new_node;
            tail = new_node;
        }
    }
    fclose(fp);
    return head;
}

void print_resume(node *head)
{
    while (head != NULL) {
        printf("%s: %s\n", head->key, head->value);
        head = head->next;
    }
}

int main()
{
    node *head = parse_resume("resume.txt");
    print_resume(head);
    return 0;
}