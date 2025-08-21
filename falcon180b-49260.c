//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <time.h>
#include <stdbool.h>

#define MAX_LENGTH 1000
#define MAX_WORDS 100
#define MAX_SENTENCES 100

char input_string[MAX_LENGTH];
char *words[MAX_WORDS];
char *sentences[MAX_SENTENCES];
int num_words = 0;
int num_sentences = 0;

void tokenize(char *str) {
    char *token = strtok(str, ",.?!;");
    while (token!= NULL) {
        if (num_words >= MAX_WORDS) {
            printf("Error: Too many words in input string.\n");
            exit(1);
        }
        words[num_words] = token;
        num_words++;
        token = strtok(NULL, ",.?!;");
    }
    if (num_words == 0) {
        printf("Error: Input string is empty.\n");
        exit(1);
    }
}

void sentence_split(char *str) {
    char *sent_start = str;
    char *sent_end = str;
    while (sent_end < str + strlen(str)) {
        if (isspace(*sent_end)) {
            if (num_sentences >= MAX_SENTENCES) {
                printf("Error: Too many sentences in input string.\n");
                exit(1);
            }
            sentences[num_sentences] = strndup(sent_start, sent_end - sent_start);
            num_sentences++;
            sent_start = sent_end + 1;
        }
        sent_end++;
    }
    if (num_sentences == 0) {
        printf("Error: Input string contains no sentences.\n");
        exit(1);
    }
}

int main() {
    printf("Enter a string to analyze:\n");
    fgets(input_string, MAX_LENGTH, stdin);
    input_string[strcspn(input_string, "\n")] = '\0';
    tokenize(input_string);
    sentence_split(input_string);
    printf("Number of words: %d\n", num_words);
    printf("Number of sentences: %d\n", num_sentences);
    for (int i = 0; i < num_words; i++) {
        printf("%s ", words[i]);
    }
    printf("\n");
    for (int i = 0; i < num_sentences; i++) {
        printf("%s\n", sentences[i]);
    }
    return 0;
}