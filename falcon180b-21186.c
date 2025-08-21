//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SENTENCES 1000
#define MAX_WORDS 1000
#define SENTENCE_LENGTH 100
#define SUMMARY_LENGTH 100

typedef struct {
    char text[MAX_SENTENCES][SENTENCE_LENGTH];
    int length;
} Sentence;

typedef struct {
    char word[MAX_WORDS][10];
    int length;
} Word;

Sentence input;
Word summary;

int main() {
    printf("Enter a text to summarize:\n");
    fgets(input.text[0], SENTENCE_LENGTH, stdin);

    int sentence_count = 0;
    char delimiter = '.';
    char *token = strtok(input.text[0], &delimiter);
    while (token!= NULL) {
        strcpy(input.text[++sentence_count], token);
        token = strtok(NULL, &delimiter);
    }
    input.length = sentence_count;

    printf("Enter the length of the summary:\n");
    scanf("%d", &summary.length);

    char *most_common_word = "";
    int highest_frequency = 0;

    for (int i = 0; i < input.length; i++) {
        char *sentence = input.text[i];
        int word_count = 0;

        char *token = strtok(sentence, " ");
        while (token!= NULL) {
            int j;
            for (j = 0; j < summary.length; j++) {
                if (strcmp(token, summary.word[j]) == 0) {
                    break;
                }
            }
            if (j == summary.length) {
                strcpy(summary.word[summary.length++], token);
            }
            word_count++;
            token = strtok(NULL, " ");
        }

        if (word_count > highest_frequency) {
            highest_frequency = word_count;
            most_common_word = sentence;
        }
    }

    printf("The most common word is: %s\n", most_common_word);
    printf("The summary is:\n");
    for (int i = 0; i < summary.length; i++) {
        printf("%s ", summary.word[i]);
    }
    printf("\n");

    return 0;
}