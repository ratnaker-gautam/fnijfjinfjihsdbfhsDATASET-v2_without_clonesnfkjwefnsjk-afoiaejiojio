//Falcon-180B DATASET v1.0 Category: Terminal Based Game ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20
#define MAX_SENTENCE_LENGTH 80

char *words[MAX_WORDS];
int num_words;

void load_words(void) {
    FILE *fp;
    char line[MAX_SENTENCE_LENGTH];
    char *token;

    num_words = 0;

    fp = fopen("words.txt", "r");
    if (fp == NULL) {
        printf("Error: could not open words.txt.\n");
        exit(1);
    }

    while (fgets(line, MAX_SENTENCE_LENGTH, fp)!= NULL && num_words < MAX_WORDS) {
        token = strtok(line, " \t\n\r\f\v");
        while (token!= NULL) {
            if (strlen(token) <= MAX_WORD_LENGTH) {
                words[num_words] = strdup(token);
                num_words++;
            }
            token = strtok(NULL, " \t\n\r\f\v");
        }
    }

    fclose(fp);
}

void generate_sentence(char *sentence) {
    int i;
    int word_count = 0;

    for (i = 0; i < MAX_SENTENCE_LENGTH - 1 && word_count < 10; i++) {
        if (word_count == 0) {
            strcat(sentence, words[rand() % num_words]);
            word_count++;
        } else {
            int j;
            char *verb = NULL;

            for (j = 0; j < num_words; j++) {
                if (strcmp(words[j], "verb") == 0) {
                    verb = words[j];
                    break;
                }
            }

            if (verb!= NULL) {
                strcat(sentence, " ");
                strcat(sentence, verb);
                strcat(sentence, " ");
                word_count++;
            }
        }
    }

    strcat(sentence, ".");
}

int main(void) {
    srand(time(NULL));
    load_words();

    char sentence[MAX_SENTENCE_LENGTH];
    int i;

    for (i = 0; i < 10; i++) {
        generate_sentence(sentence);
        printf("%s\n", sentence);
    }

    return 0;
}