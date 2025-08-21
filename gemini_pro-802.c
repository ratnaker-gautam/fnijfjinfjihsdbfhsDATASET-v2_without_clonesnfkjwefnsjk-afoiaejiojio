//GEMINI-pro DATASET v1.0 Category: Ebook reader ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

typedef struct _node {
    char *word;
    int count;
    struct _node *next;
} node;

node *head = NULL;

int main() {
    FILE *fp;
    char *filename = "book.txt";
    char buffer[1024];
    char *pch;
    int i;

    fp = fopen(filename, "r");
    if (fp == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    while (fgets(buffer, sizeof(buffer), fp)) {
        pch = strtok(buffer, " ,.-");
        while (pch != NULL) {
            if (isalpha(*pch)) {
                i = 0;
                while (pch[i] != '\0') {
                    pch[i] = tolower(pch[i]);
                    i++;
                }
                node *p = head;
                while (p != NULL) {
                    if (strcmp(p->word, pch) == 0) {
                        p->count++;
                        break;
                    }
                    p = p->next;
                }
                if (p == NULL) {
                    node *new_node = malloc(sizeof(node));
                    new_node->word = malloc(strlen(pch) + 1);
                    strcpy(new_node->word, pch);
                    new_node->count = 1;
                    new_node->next = head;
                    head = new_node;
                }
            }
            pch = strtok(NULL, " ,.-");
        }
    }

    fclose(fp);

    node *p = head;
    while (p != NULL) {
        printf("%s: %d\n", p->word, p->count);
        p = p->next;
    }

    return EXIT_SUCCESS;
}