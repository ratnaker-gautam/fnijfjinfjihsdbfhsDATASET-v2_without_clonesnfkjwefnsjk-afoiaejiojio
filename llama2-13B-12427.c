//LLAMA2-13B DATASET v1.0 Category: Data mining ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_DEPTH 5
#define MAX_LEN 100

struct node {
    char *word;
    int frequency;
    struct node *next;
};

struct node* get_word_frequency(char *text, int len) {
    struct node *head = NULL, *cur = NULL;
    int i, j;

    for (i = 0; i < len; i++) {
        if (isalpha(text[i])) {
            char *word = strndup(text + i, (i - j) > 1 ? (i - j) : 1);
            j = i + 1;

            if (cur == NULL) {
                head = cur = (struct node*) malloc(sizeof(struct node));
                cur->word = word;
                cur->frequency = 1;
            } else {
                cur->next = (struct node*) malloc(sizeof(struct node));
                cur = cur->next;
                cur->word = word;
                cur->frequency = 1;
            }
        }
    }

    return head;
}

void print_word_frequency(struct node *head) {
    struct node *cur = head;

    while (cur != NULL) {
        printf("%s: %d\n", cur->word, cur->frequency);
        cur = cur->next;
    }
}

int main() {
    char text[] = "The quick brown fox jumps over the lazy dog";
    int len = strlen(text);

    struct node *head = get_word_frequency(text, len);
    print_word_frequency(head);

    return 0;
}