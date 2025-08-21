//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000

struct word_count {
    char word[50];
    int count;
};

int main() {
    char input[1000];
    char *token;
    struct word_count words[MAX_WORDS];
    int num_words = 0;
    int i;

    printf("Enter text to analyze: ");
    fgets(input, sizeof(input), stdin);

    // Tokenize input
    token = strtok(input, " \n\t\r\f\v");
    while (token!= NULL) {
        if (num_words >= MAX_WORDS) {
            printf("Error: too many words.\n");
            exit(1);
        }
        strcpy(words[num_words].word, token);
        words[num_words].count = 1;
        num_words++;
        token = strtok(NULL, " \n\t\r\f\v");
    }

    // Sort words by count
    for (i = 0; i < num_words - 1; i++) {
        int j;
        for (j = i + 1; j < num_words; j++) {
            if (words[j].count > words[i].count) {
                struct word_count temp = words[i];
                words[i] = words[j];
                words[j] = temp;
            }
        }
    }

    // Print results
    printf("Word counts:\n");
    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}