//GEMINI-pro DATASET v1.0 Category: Building a JSON Parser ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct node {
    char *key;
    char *value;
    struct node *next;
} node;

typedef struct json {
    node *head;
} json;

json *new_json() {
    json *j = malloc(sizeof(json));
    j->head = NULL;
    return j;
}

void add_to_json(json *j, char *key, char *value) {
    node *n = malloc(sizeof(node));
    n->key = key;
    n->value = value;
    n->next = NULL;

    if (j->head == NULL) {
        j->head = n;
    } else {
        node *cur = j->head;
        while (cur->next != NULL) {
            cur = cur->next;
        }
        cur->next = n;
    }
}

char *get_from_json(json *j, char *key) {
    node *cur = j->head;
    while (cur != NULL) {
        if (strcmp(cur->key, key) == 0) {
            return cur->value;
        }
        cur = cur->next;
    }
    return NULL;
}

void print_json(json *j) {
    node *cur = j->head;
    printf("{");
    while (cur != NULL) {
        printf("\"%s\": \"%s\",", cur->key, cur->value);
        cur = cur->next;
    }
    printf("}");
}

void free_json(json *j) {
    node *cur = j->head;
    while (cur != NULL) {
        node *tmp = cur;
        cur = cur->next;
        free(tmp->key);
        free(tmp->value);
        free(tmp);
    }
    free(j);
}

int main() {
    json *j = new_json();

    add_to_json(j, "name", "John Doe");
    add_to_json(j, "age", "30");
    add_to_json(j, "occupation", "Software Engineer");

    print_json(j);

    printf("\n");

    char *name = get_from_json(j, "name");
    printf("Name: %s\n", name);

    free_json(j);

    return 0;
}