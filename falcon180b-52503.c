//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000

typedef struct {
    char *english;
    char *cat;
} Word;

int main() {
    FILE *fp;
    char line[1024];
    int num_words = 0;
    Word words[MAX_WORDS];

    // Open the dictionary file
    fp = fopen("dictionary.txt", "r");
    if (fp == NULL) {
        printf("Error opening dictionary file.\n");
        exit(1);
    }

    // Read the words from the file
    while (fgets(line, sizeof(line), fp)!= NULL) {
        char *word = strtok(line, " \t\r\n");
        while (word!= NULL) {
            if (num_words >= MAX_WORDS) {
                printf("Dictionary too large.\n");
                exit(1);
            }
            words[num_words].english = strdup(word);
            words[num_words].cat = NULL;
            num_words++;
            word = strtok(NULL, " \t\r\n");
        }
    }
    fclose(fp);

    // Translate sentences
    char sentence[1024];
    while (fgets(sentence, sizeof(sentence), stdin)!= NULL) {
        char *token = strtok(sentence, " \t\r\n");
        while (token!= NULL) {
            int i;
            for (i = 0; i < num_words; i++) {
                if (strcmp(token, words[i].english) == 0) {
                    printf("%s ", words[i].cat);
                    break;
                }
            }
            if (i == num_words) {
                printf("%s ", token);
            }
            token = strtok(NULL, " \t\r\n");
        }
        printf("\n");
    }

    return 0;
}