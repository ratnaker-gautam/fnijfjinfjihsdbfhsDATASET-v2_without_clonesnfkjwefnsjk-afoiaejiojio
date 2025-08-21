//Falcon-180B DATASET v1.0 Category: Building a XML Parser ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct {
    char *name;
    char *value;
    struct element *next;
} element;

typedef struct {
    element *head;
    element *tail;
} list;

list *create_list() {
    list *l = (list *)malloc(sizeof(list));
    l->head = NULL;
    l->tail = NULL;
    return l;
}

void add_element(list *l, char *name, char *value) {
    element *e = (element *)malloc(sizeof(element));
    e->name = strdup(name);
    e->value = strdup(value);
    e->next = NULL;
    if (l->head == NULL) {
        l->head = e;
        l->tail = e;
    } else {
        l->tail->next = e;
        l->tail = e;
    }
}

void print_list(list *l) {
    element *e = l->head;
    while (e!= NULL) {
        printf("<%s>%s</%s>", e->name, e->value, e->name);
        e = e->next;
    }
}

int main() {
    char xml[1000];
    FILE *fp;
    list *l = create_list();
    fp = fopen("example.xml", "r");
    if (fp == NULL) {
        printf("Error: Could not open file.\n");
        exit(1);
    }
    while (fgets(xml, sizeof(xml), fp)!= NULL) {
        int i = 0;
        while (xml[i]!= '<') {
            i++;
        }
        char *name = (char *)malloc(sizeof(char) * (i - 1));
        memcpy(name, xml, i - 1);
        name[i - 1] = '\0';
        i++;
        while (xml[i]!= '>') {
            i++;
        }
        char *value = (char *)malloc(sizeof(char) * (i - 1));
        memcpy(value, xml + i + 1, strlen(xml + i + 1) - 1);
        value[strlen(xml + i + 1) - 1] = '\0';
        add_element(l, name, value);
    }
    fclose(fp);
    print_list(l);
    return 0;
}