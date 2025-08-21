//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: ephemeral
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>

typedef struct node_st {
    char *word;
    int count;
    struct node_st *next;
} node_t;

int main() {
    node_t *head = NULL;
    char buf[1024];
    char *p;
    int count = 0;

    while (fgets(buf, sizeof(buf), stdin) != NULL) {
        p = strtok(buf, " \t\n\r");
        while (p != NULL) {
            node_t *n = head;
            while (n != NULL) {
                if (strcmp(n->word, p) == 0) {
                    n->count++;
                    break;
                }
                n = n->next;
            }
            if (n == NULL) {
                n = malloc(sizeof(node_t));
                n->word = malloc(strlen(p) + 1);
                strcpy(n->word, p);
                n->count = 1;
                n->next = head;
                head = n;
            }
            p = strtok(NULL, " \t\n\r");
        }
        count++;
    }

    printf("Word frequency: %d\n", count);
    while (head != NULL) {
        printf("%s: %d\n", head->word, head->count);
        node_t *n = head;
        head = head->next;
        free(n->word);
        free(n);
    }

    return 0;
}