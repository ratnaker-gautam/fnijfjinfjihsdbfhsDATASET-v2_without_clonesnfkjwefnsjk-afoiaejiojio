//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: minimalist
#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_NUM_WORDS 1000000

struct word_node {
    char word[MAX_WORD_LENGTH];
    int count;
    struct word_node *next;
};

struct word_node *word_list = NULL;
int num_words = 0;

void add_word(char *word) {
    struct word_node *new_node = (struct word_node *) malloc(sizeof(struct word_node));
    if (new_node == NULL) {
        printf("Error: Out of memory\n");
        exit(1);
    }
    strcpy(new_node->word, word);
    new_node->count = 1;
    new_node->next = NULL;
    if (word_list == NULL) {
        word_list = new_node;
    } else {
        struct word_node *temp = word_list;
        while (temp->next!= NULL) {
            temp = temp->next;
        }
        temp->next = new_node;
    }
    num_words++;
}

void print_word_list() {
    struct word_node *temp = word_list;
    while (temp!= NULL) {
        printf("%s: %d\n", temp->word, temp->count);
        temp = temp->next;
    }
}

int main() {
    char line[MAX_WORD_LENGTH];
    char word[MAX_WORD_LENGTH];
    FILE *file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open file\n");
        exit(1);
    }
    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        char *ptr = strtok(line, ",.?!;:");
        while (ptr!= NULL) {
            if (strlen(ptr) > MAX_WORD_LENGTH - 1) {
                printf("Error: Word too long\n");
                exit(1);
            }
            strcpy(word, ptr);
            for (int i = 0; i < strlen(word); i++) {
                if (!isalpha(word[i])) {
                    word[i] = '\0';
                }
            }
            add_word(word);
            ptr = strtok(NULL, ",.?!;:");
        }
    }
    fclose(file);
    print_word_list();
    return 0;
}