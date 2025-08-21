//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: recursive
#include<stdio.h>
#include<ctype.h>
#include<string.h>
#include<stdlib.h>
#include<stdbool.h>

#define MAX_WORDS 10000
#define MAX_WORD_LEN 20

struct word_list {
    char word[MAX_WORD_LEN];
    bool is_correct;
};

void init_word_list(struct word_list *list) {
    list->word[0] = '\0';
    list->is_correct = true;
}

void add_word(struct word_list *list, char *word) {
    strcpy(list->word, word);
    list->is_correct = true;
}

bool check_word(struct word_list *list, char *word) {
    if (strcmp(list->word, word) == 0) {
        return list->is_correct;
    }
    return false;
}

void mark_incorrect(struct word_list *list) {
    list->is_correct = false;
}

void spell_check(char *text, struct word_list *word_list, int num_words) {
    int i, j, len;
    char word[MAX_WORD_LEN];

    for (i = 0; i < strlen(text); i++) {
        if (isalpha(text[i])) {
            word[0] = tolower(text[i]);
            len = 1;
            while (i < strlen(text) && isalnum(text[i])) {
                strncat(word, &text[i], 1);
                i++;
                len++;
            }
            word[len] = '\0';

            bool found = false;
            for (j = 0; j < num_words; j++) {
                if (check_word(&word_list[j], word)) {
                    found = true;
                    break;
                }
            }

            if (!found) {
                printf("Possible spelling mistake: %s\n", word);
            }
        }
    }
}

int main() {
    char text[] = "This is a sample text for spell checking. It contains some common spelling mistakes.";
    struct word_list word_list[MAX_WORDS];
    int num_words = 0;

    init_word_list(&word_list[num_words]);
    add_word(&word_list[num_words], "sample");
    num_words++;

    init_word_list(&word_list[num_words]);
    add_word(&word_list[num_words], "text");
    num_words++;

    init_word_list(&word_list[num_words]);
    add_word(&word_list[num_words], "spell");
    num_words++;

    spell_check(text, word_list, num_words);

    return 0;
}