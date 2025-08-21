//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_WORDS 100000
#define WORD_LENGTH 10

struct word_t {
    char word[WORD_LENGTH];
    int count;
};

struct word_t words[MAX_WORDS];
int num_words;

void load_words(char *filename) {
    FILE *fp;
    char line[1000];
    char word[WORD_LENGTH];
    int count = 0;

    fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: could not open file %s\n", filename);
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        char *p = line;
        while (*p!= '\0') {
            if (isalpha(*p)) {
                strncpy(word, p, WORD_LENGTH);
                word[WORD_LENGTH - 1] = '\0';
                int i;
                for (i = 0; i < num_words; i++) {
                    if (strcmp(words[i].word, word) == 0) {
                        words[i].count++;
                        break;
                    }
                }
                if (i == num_words) {
                    strcpy(words[num_words].word, word);
                    words[num_words].count = 1;
                    num_words++;
                }
            }
            p++;
        }
    }

    fclose(fp);
}

int is_spam(char *message) {
    int i, j;
    int spam_count = 0;

    for (i = 0; i < strlen(message); i++) {
        if (isalpha(message[i])) {
            for (j = 0; j < num_words; j++) {
                if (strstr(message, words[j].word)!= NULL) {
                    spam_count++;
                    break;
                }
            }
        }
    }

    if (spam_count >= 5) {
        return 1;
    } else {
        return 0;
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    load_words(argv[1]);

    char message[1000];
    printf("Enter message: ");
    fgets(message, sizeof(message), stdin);

    if (is_spam(message)) {
        printf("Message is spam\n");
    } else {
        printf("Message is not spam\n");
    }

    return 0;
}