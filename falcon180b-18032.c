//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 100

char *words[MAX_WORDS];
int num_words = 0;

void read_words_file(char *filename) {
    FILE *fp = fopen(filename, "r");
    char line[1024];
    char *word;
    int i = 0;

    if (fp == NULL) {
        printf("Error: could not open %s\n", filename);
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        word = strtok(line, " \t\n\r\f\v.,!?;:\"'");

        while (word!= NULL) {
            if (i >= MAX_WORDS) {
                printf("Error: too many words in %s\n", filename);
                exit(1);
            }

            words[i] = strdup(word);
            i++;

            word = strtok(NULL, " \t\n\r\f\v.,!?;:\"'");
        }
    }

    fclose(fp);
}

int is_spam(char *message) {
    int i, j;
    int num_spam_words = 0;

    for (i = 0; i < strlen(message); i++) {
        if (isalpha(message[i])) {
            for (j = 0; j < num_words; j++) {
                if (strcasecmp(message + i, words[j]) == 0) {
                    num_spam_words++;
                    break;
                }
            }
        }
    }

    if (num_spam_words >= 3) {
        return 1;
    } else {
        return 0;
    }
}

int main(int argc, char *argv[]) {
    if (argc!= 3) {
        printf("Usage: %s <words_file> <message_file>\n", argv[0]);
        exit(1);
    }

    read_words_file(argv[1]);

    FILE *fp = fopen(argv[2], "r");
    char line[1024];

    while (fgets(line, sizeof(line), fp)!= NULL) {
        if (is_spam(line)) {
            printf("%s is spam\n", line);
        } else {
            printf("%s is not spam\n", line);
        }
    }

    fclose(fp);

    return 0;
}