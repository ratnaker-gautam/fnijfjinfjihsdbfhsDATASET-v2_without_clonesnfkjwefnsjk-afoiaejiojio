//Falcon2-11B DATASET v1.0 Category: Network Topology Mapper ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char **argv)
{
    // Network Topology Mapper
    struct Node {
        char *name;
        int num_links;
        struct Node *next;
    };

    struct Node *head = NULL;

    struct Node *add_node(char *name, int num_links)
    {
        struct Node *new_node = malloc(sizeof(struct Node));
        new_node->name = strdup(name);
        new_node->num_links = num_links;
        new_node->next = NULL;

        if (head == NULL) {
            head = new_node;
        } else {
            struct Node *curr = head;
            while (curr->next!= NULL) {
                curr = curr->next;
            }
            curr->next = new_node;
        }

        return new_node;
    }

    struct Node *remove_node(char *name)
    {
        struct Node *curr = head;
        struct Node *prev = NULL;
        while (curr!= NULL && strcmp(curr->name, name)!= 0) {
            prev = curr;
            curr = curr->next;
        }
        if (curr == NULL) {
            return NULL;
        }
        if (prev == NULL) {
            head = curr->next;
        } else {
            prev->next = curr->next;
        }
        free(curr->name);
        free(curr);
        return curr;
    }

    struct Node *search_node(char *name)
    {
        struct Node *curr = head;
        while (curr!= NULL && strcmp(curr->name, name)!= 0) {
            curr = curr->next;
        }
        return curr;
    }

    int main_func()
    {
        add_node("A", 2);
        add_node("B", 1);
        add_node("C", 1);
        add_node("D", 1);
        add_node("E", 2);

        remove_node("B");

        struct Node *curr = search_node("A");
        printf("Found %s\n", curr->name);

        return 0;
    }

    main_func();

    return 0;
}