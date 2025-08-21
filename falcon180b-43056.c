//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCE_LENGTH 1000
#define MAX_SENTENCES 1000
#define SUMMARY_LENGTH_PERCENTAGE 50

typedef struct sentence {
    char text[MAX_SENTENCE_LENGTH];
    int length;
} Sentence;

void tokenize(char* text, Sentence* sentences, int num_sentences) {
    int i = 0;
    char* current_sentence = strtok(text, ".");
    while(current_sentence!= NULL && i < num_sentences) {
        strcpy(sentences[i].text, current_sentence);
        sentences[i].length = strlen(current_sentence);
        i++;
        current_sentence = strtok(NULL, ".");
    }
}

void generate_summary(Sentence* sentences, int num_sentences, int summary_length) {
    int i, j;
    Sentence* summary = malloc(sizeof(Sentence) * summary_length);
    for(i = 0, j = 0; i < num_sentences && j < summary_length; i++) {
        if(sentences[i].length > summary_length) {
            summary[j].text[summary_length - 1] = '.';
            strncpy(summary[j].text, sentences[i].text, summary_length - 1);
            summary[j++].length = summary_length;
        } else {
            strcpy(summary[j++].text, sentences[i].text);
            summary[j-1].length = sentences[i].length;
        }
    }
    printf("Summary:\n");
    for(i = 0; i < j; i++) {
        printf("%s\n", summary[i].text);
    }
    free(summary);
}

int main() {
    FILE* file;
    char text[MAX_SENTENCE_LENGTH * MAX_SENTENCES];
    int num_sentences = 0;
    Sentence sentences[MAX_SENTENCES];
    int summary_length = (int) (MAX_SENTENCES * SUMMARY_LENGTH_PERCENTAGE / 100.0);

    file = fopen("input.txt", "r");
    if(file == NULL) {
        printf("Error: could not open input file.\n");
        return 1;
    }

    fgets(text, MAX_SENTENCE_LENGTH * MAX_SENTENCES, file);
    fclose(file);

    tokenize(text, sentences, MAX_SENTENCES);
    generate_summary(sentences, num_sentences, summary_length);

    return 0;
}