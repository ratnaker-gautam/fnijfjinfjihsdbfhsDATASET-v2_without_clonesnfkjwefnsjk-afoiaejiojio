//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCE_LENGTH 1000
#define MAX_WORDS_IN_SENTENCE 100
#define MAX_SENTENCES 1000
#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 50

char sentences[MAX_SENTENCES][MAX_SENTENCE_LENGTH];
int num_sentences;
char words[MAX_WORDS][MAX_WORD_LENGTH];
int num_words;

void read_sentences(FILE *input_file) {
    char sentence[MAX_SENTENCE_LENGTH];
    int sentence_length = 0;
    while (fgets(sentence, MAX_SENTENCE_LENGTH, input_file)!= NULL) {
        int word_count = 0;
        char *token = strtok(sentence, ",.?!;:");
        while (token!= NULL) {
            if (word_count >= MAX_WORDS_IN_SENTENCE) {
                break;
            }
            strcpy(words[num_words], token);
            num_words++;
            word_count++;
            token = strtok(NULL, ",.?!;:");
        }
        num_sentences++;
        strcpy(sentences[num_sentences - 1], sentence);
    }
}

void generate_summary(int num_sentences_to_keep) {
    int i, j;
    for (i = 0; i < num_sentences; i++) {
        for (j = 0; j < num_words; j++) {
            if (strstr(sentences[i], words[j])!= NULL) {
                break;
            }
        }
        if (j == num_words) {
            printf("%s\n", sentences[i]);
        }
    }
}

int main(int argc, char *argv[]) {
    FILE *input_file;
    input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }
    read_sentences(input_file);
    fclose(input_file);

    int num_sentences_to_keep;
    printf("Enter the number of sentences to keep in the summary: ");
    scanf("%d", &num_sentences_to_keep);

    generate_summary(num_sentences_to_keep);

    return 0;
}