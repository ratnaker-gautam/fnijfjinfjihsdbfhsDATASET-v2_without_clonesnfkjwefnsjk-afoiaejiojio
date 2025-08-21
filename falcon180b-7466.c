//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: funny
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>
#include<stdbool.h>

#define MAX_WORDS 100000
#define MAX_WORD_LENGTH 20

struct word_node {
    char word[MAX_WORD_LENGTH];
    int frequency;
    struct word_node *next;
};

struct word_node *word_table[MAX_WORDS];

void init_word_table() {
    for (int i = 0; i < MAX_WORDS; i++) {
        word_table[i] = NULL;
    }
}

void insert_word(char *word) {
    int length = strlen(word);
    if (length > MAX_WORD_LENGTH) {
        printf("Error: Word '%s' is too long.\n", word);
        return;
    }

    struct word_node *current = word_table[hash(word)];

    while (current!= NULL) {
        if (strcmp(current->word, word) == 0) {
            current->frequency++;
            return;
        }
        current = current->next;
    }

    current = (struct word_node*)malloc(sizeof(struct word_node));
    strcpy(current->word, word);
    current->frequency = 1;
    current->next = word_table[hash(word)];
    word_table[hash(word)] = current;
}

int hash(char *word) {
    int hash_value = 0;
    for (int i = 0; i < strlen(word); i++) {
        hash_value += tolower(word[i]) - 'a';
    }
    return hash_value % MAX_WORDS;
}

void print_word_table() {
    printf("Word\tFrequency\n");
    for (int i = 0; i < MAX_WORDS; i++) {
        struct word_node *current = word_table[i];
        while (current!= NULL) {
            printf("%s\t%d\n", current->word, current->frequency);
            current = current->next;
        }
    }
}

int main() {
    init_word_table();

    char input_string[1000];
    printf("Enter a string to spell check:\n");
    fgets(input_string, 1000, stdin);

    char *word = strtok(input_string, " ");
    while (word!= NULL) {
        insert_word(word);
        word = strtok(NULL, " ");
    }

    printf("Word\tFrequency\n");
    for (int i = 0; i < MAX_WORDS; i++) {
        struct word_node *current = word_table[i];
        while (current!= NULL) {
            printf("%s\t%d\n", current->word, current->frequency);
            current = current->next;
        }
    }

    return 0;
}