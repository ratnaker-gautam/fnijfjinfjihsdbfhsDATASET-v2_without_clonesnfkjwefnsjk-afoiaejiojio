//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_WORD_LEN 20

typedef struct {
    char *english;
    char *alien;
} word_pair;

word_pair dictionary[MAX_WORDS];
int num_words;

void load_dictionary(void) {
    // Load dictionary from file
    FILE *fp = fopen("dictionary.txt", "r");
    if (fp == NULL) {
        printf("Error: could not open dictionary file.\n");
        exit(1);
    }

    char line[100];
    while (fgets(line, sizeof(line), fp)!= NULL) {
        char *word = strtok(line, " \t\n\r\f\v");
        if (word == NULL) {
            continue;
        }

        char *alien_word = strtok(NULL, " \t\n\r\f\v");
        if (alien_word == NULL) {
            printf("Error: invalid dictionary format.\n");
            exit(1);
        }

        int len = strlen(word);
        if (len > MAX_WORD_LEN) {
            printf("Error: word '%s' is too long.\n", word);
            exit(1);
        }

        int alien_len = strlen(alien_word);
        if (alien_len > MAX_WORD_LEN) {
            printf("Error: alien word '%s' is too long.\n", alien_word);
            exit(1);
        }

        dictionary[num_words].english = strdup(word);
        dictionary[num_words].alien = strdup(alien_word);
        num_words++;
    }

    fclose(fp);
}

void translate_sentence(char *sentence) {
    int len = strlen(sentence);
    char *token = strtok(sentence, " \t\n\r\f\v,.?!;:");

    while (token!= NULL) {
        int i;
        for (i = 0; i < num_words; i++) {
            if (strcmp(token, dictionary[i].english) == 0) {
                printf("%s ", dictionary[i].alien);
                break;
            }
        }

        if (i == num_words) {
            printf("%s ", token);
        }

        token = strtok(NULL, " \t\n\r\f\v,.?!;:");
    }

    printf("\n");
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <sentence>\n", argv[0]);
        return 1;
    }

    load_dictionary();

    translate_sentence(argv[1]);

    return 0;
}