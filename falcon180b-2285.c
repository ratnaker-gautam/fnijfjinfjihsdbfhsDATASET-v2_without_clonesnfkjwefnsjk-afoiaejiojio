//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 50

char *words[MAX_WORDS];
int num_words;

void load_words(char *filename) {
    FILE *fp;
    char line[MAX_WORD_LEN];
    char *word;
    int i;

    fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: could not open %s\n", filename);
        exit(1);
    }

    num_words = 0;
    while (fgets(line, MAX_WORD_LEN, fp)!= NULL) {
        word = strtok(line, " \t\n\r");
        while (word!= NULL) {
            if (strlen(word) > 0) {
                for (i = 0; i < num_words; i++) {
                    if (strcmp(words[i], word) == 0) {
                        break;
                    }
                }
                if (i == num_words) {
                    words[num_words++] = strdup(word);
                }
            }
            word = strtok(NULL, " \t\n\r");
        }
    }

    fclose(fp);
}

int is_spam(char *message) {
    int i;
    int spam_count = 0;

    for (i = 0; i < strlen(message); i++) {
        if (!isalpha(message[i])) {
            spam_count++;
        }
    }

    if (spam_count > (strlen(message) / 4)) {
        return 1;
    }

    for (i = 0; i < num_words; i++) {
        if (strstr(message, words[i])!= NULL) {
            return 1;
        }
    }

    return 0;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <message>\n", argv[0]);
        return 1;
    }

    load_words("words.txt");

    char *message = argv[1];
    if (is_spam(message)) {
        printf("Spam detected!\n");
    } else {
        printf("No spam detected.\n");
    }

    return 0;
}