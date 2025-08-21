//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_NUM_WORDS 100

char *words[MAX_NUM_WORDS];
int num_words = 0;

void init() {
    for (int i = 0; i < MAX_NUM_WORDS; i++) {
        words[i] = NULL;
    }
    num_words = 0;
}

void add_word(char *word) {
    if (num_words >= MAX_NUM_WORDS) {
        printf("Error: Maximum number of words reached.\n");
        return;
    }
    words[num_words++] = strdup(word);
}

int compare_words(char *word1, char *word2) {
    int len1 = strlen(word1);
    int len2 = strlen(word2);
    int min_len = (len1 < len2)? len1 : len2;
    for (int i = 0; i < min_len; i++) {
        if (tolower(word1[i])!= tolower(word2[i])) {
            return tolower(word1[i]) - tolower(word2[i]);
        }
    }
    return len1 - len2;
}

void sort_words() {
    for (int i = 0; i < num_words - 1; i++) {
        for (int j = i + 1; j < num_words; j++) {
            if (compare_words(words[i], words[j]) > 0) {
                char *temp = words[i];
                words[i] = words[j];
                words[j] = temp;
            }
        }
    }
}

void print_words() {
    for (int i = 0; i < num_words; i++) {
        printf("%s\n", words[i]);
    }
}

int main() {
    init();
    char input[MAX_WORD_LENGTH];
    while (fgets(input, MAX_WORD_LENGTH, stdin)!= NULL) {
        if (strlen(input) > 0 && input[strlen(input) - 1] == '\n') {
            input[strlen(input) - 1] = '\0';
        }
        char *word = strtok(input, " \t\r\n\f\v");
        while (word!= NULL) {
            add_word(word);
            word = strtok(NULL, " \t\r\n\f\v");
        }
    }
    sort_words();
    print_words();
    return 0;
}