//MISTRAL-7B DATASET v1.0 Category: Mailing list manager ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define TABLE_SIZE 101

typedef struct HashNode {
    char email[50];
    int subscribed;
    struct HashNode *next;
} HashNode;

HashNode *table[TABLE_SIZE];

void init_table() {
    int i;
    for (i = 0; i < TABLE_SIZE; i++) {
        table[i] = NULL;
    }
}

unsigned int hash(char *email) {
    unsigned int hash = 0;
    int c;

    while ((c = *email++)) {
        hash = ((hash << 5) + hash) + c; /* hash * 33 + c */
    }

    return hash % TABLE_SIZE;
}

void add_email(char *email, int subscribed) {
    unsigned int index = hash(email);
    HashNode *new_node = (HashNode *) malloc(sizeof(HashNode));

    strcpy(new_node->email, email);
    new_node->subscribed = subscribed;
    new_node->next = table[index];

    table[index] = new_node;
}

void remove_email(char *email) {
    unsigned int index = hash(email);
    HashNode *current = table[index], *previous = NULL;

    while (current != NULL) {
        if (strcmp(current->email, email) == 0) {
            if (previous == NULL) {
                table[index] = current->next;
            } else {
                previous->next = current->next;
            }
            free(current);
            break;
        }
        previous = current;
        current = current->next;
    }
}

void view_list() {
    int i;

    printf("Mailing List:\n");
    for (i = 0; i < TABLE_SIZE; i++) {
        HashNode *node = table[i];

        while (node != NULL) {
            printf("%s%s\n", node->email, node->subscribed ? " (Subscribed)" : " (Unsubscribed)");
            node = node->next;
        }
    }
}

int main() {
    char command[50], email[50];
    int subscribe;

    init_table();

    while (1) {
        printf("> ");
        scanf("%s", command);

        if (strcmp(command, "init") == 0) {
            init_table();
            continue;
        }

        sscanf(command, "%s %s %d", command, email, &subscribe);

        if (strcmp(command, "add") == 0) {
            add_email(email, subscribe);
        } else if (strcmp(command, "remove") == 0) {
            remove_email(email);
        } else if (strcmp(command, "view") == 0) {
            view_list();
        } else if (strcmp(command, "quit") == 0) {
            break;
        } else {
            printf("Invalid command.\n");
        }
    }

    return 0;
}