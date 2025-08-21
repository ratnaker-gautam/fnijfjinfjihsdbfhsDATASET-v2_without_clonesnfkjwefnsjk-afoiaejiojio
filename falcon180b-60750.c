//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <regex.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 100

typedef struct {
    char *word;
    int freq;
} word_freq_t;

word_freq_t *word_freq_table = NULL;
int word_freq_size = 0;

regex_t *spam_regex = NULL;

void tokenize_string(char *str) {
    char *token = strtok(str, ",.!?;:");
    while (token!= NULL) {
        remove_punctuation(token);
        add_word(token);
        token = strtok(NULL, ",.!?;:");
    }
}

void remove_punctuation(char *word) {
    char *p = word;
    while (*p!= '\0') {
        if (!isalnum(*p)) {
            *p = '\0';
        }
        p++;
    }
}

void add_word(char *word) {
    if (word_freq_size == MAX_WORDS) {
        printf("Error: Cannot add more words to the table.\n");
        return;
    }
    word_freq_table = realloc(word_freq_table, sizeof(word_freq_t) * (word_freq_size + 1));
    word_freq_table[word_freq_size].word = strdup(word);
    word_freq_table[word_freq_size].freq = 1;
    word_freq_size++;
}

int is_spam(char *str) {
    int i;
    for (i = 0; i < word_freq_size; i++) {
        if (strstr(str, word_freq_table[i].word)!= NULL) {
            word_freq_table[i].freq++;
            return 1;
        }
    }
    return 0;
}

int main() {
    char *str = "Make money fast! Buy now! Limited time offer!";
    tokenize_string(str);
    spam_regex = malloc(sizeof(regex_t));
    regcomp(spam_regex, "\\b(?:make|earn|get|win)\\s*(?:money|cash|prize|gift)\\b", REG_ICASE);
    if (is_spam(str)) {
        printf("Spam detected!\n");
    } else {
        printf("No spam detected.\n");
    }
    return 0;
}