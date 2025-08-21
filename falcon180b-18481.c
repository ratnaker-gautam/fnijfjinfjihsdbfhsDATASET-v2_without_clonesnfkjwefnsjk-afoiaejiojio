//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LEN 20

struct word {
    int count;
    char word[MAX_WORD_LEN];
};

int main() {
    FILE *fp;
    char line[1024];
    char word[MAX_WORD_LEN];
    struct word words[MAX_WORDS];
    int num_words = 0;

    fp = fopen("spam.txt", "r");
    if (fp == NULL) {
        printf("Error opening file!\n");
        exit(1);
    }

    // read in all the words
    while (fgets(line, sizeof(line), fp)!= NULL) {
        char *ptr = line;
        while ((ptr = strtok(ptr, " \t\r\n\f\v"))!= NULL) {
            int word_len = strlen(ptr);
            if (word_len > MAX_WORD_LEN) {
                printf("Warning: word '%s' is too long!\n", ptr);
            } else {
                strcpy(word, ptr);
                for (int i = 0; i < word_len; i++) {
                    if (!isalnum(word[i])) {
                        word[i] = '\0';
                    }
                }
                int word_index = find_word(words, num_words, word);
                if (word_index == -1) {
                    words[num_words].count = 1;
                    strcpy(words[num_words].word, word);
                    num_words++;
                } else {
                    words[word_index].count++;
                }
            }
        }
    }

    // print out the spam words
    for (int i = 0; i < num_words; i++) {
        if (words[i].count > 1) {
            printf("Spam word '%s' appears %d times\n", words[i].word, words[i].count);
        }
    }

    fclose(fp);
    return 0;
}

int find_word(struct word words[], int num_words, char word[]) {
    for (int i = 0; i < num_words; i++) {
        if (strcmp(words[i].word, word) == 0) {
            return i;
        }
    }
    return -1;
}