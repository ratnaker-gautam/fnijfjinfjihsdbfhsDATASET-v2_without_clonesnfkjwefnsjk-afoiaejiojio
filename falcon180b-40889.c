//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 50000
#define MAX_WORD_LENGTH 50

struct word_t {
    char word[MAX_WORD_LENGTH];
    int count;
};

int compare_words(const void *a, const void *b) {
    const struct word_t *word_a = (const struct word_t *)a;
    const struct word_t *word_b = (const struct word_t *)b;

    return strcmp(word_a->word, word_b->word);
}

int is_spam(const char *email) {
    FILE *fp;
    char line[1024];
    int total_words = 0;
    int spam_words = 0;
    struct word_t words[MAX_WORDS];

    fp = fopen("spam_words.txt", "r");
    if (fp == NULL) {
        fprintf(stderr, "Error opening spam_words.txt\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        char *word = strtok(line, " \t\n\r\f\v,:;\"'()[]{}<>?@#!$%^&*+=-");
        while (word!= NULL) {
            int i;
            for (i = 0; i < total_words; i++) {
                if (strcmp(words[i].word, word) == 0) {
                    words[i].count++;
                    break;
                }
            }
            if (i == total_words) {
                if (total_words >= MAX_WORDS) {
                    fprintf(stderr, "Too many words in spam_words.txt\n");
                    exit(1);
                }
                strcpy(words[total_words].word, word);
                words[total_words].count = 1;
                total_words++;
            }
            word = strtok(NULL, " \t\n\r\f\v,:;\"'()[]{}<>?@#!$%^&*+=-");
        }
    }

    fclose(fp);

    while ((spam_words = 0) && (total_words > 0)) {
        qsort(words, total_words, sizeof(struct word_t), compare_words);

        int i;
        for (i = 0; i < total_words; i++) {
            if (strstr(email, words[i].word)!= NULL) {
                spam_words = 1;
                break;
            }
        }

        if (!spam_words) {
            total_words--;
            memmove(words, words + 1, sizeof(struct word_t) * (total_words - 1));
        }
    }

    return spam_words;
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <email>\n", argv[0]);
        exit(1);
    }

    char *email = argv[1];

    if (is_spam(email)) {
        fprintf(stdout, "SPAM\n");
    } else {
        fprintf(stdout, "NOT SPAM\n");
    }

    return 0;
}