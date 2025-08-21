//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SENTENCE_LENGTH 1000 // Maximum length of a sentence
#define MAX_SENTENCES 1000 // Maximum number of sentences
#define MIN_SENTENCE_LENGTH 5 // Minimum length of a sentence

typedef struct {
    char text[MAX_SENTENCE_LENGTH]; // Text of the sentence
    int length; // Length of the sentence
} Sentence;

void read_sentences(Sentence sentences[], int *num_sentences) {
    FILE *file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error: Unable to open input file.\n");
        exit(1);
    }

    int sentence_count = 0;
    while (fgets(sentences[sentence_count].text, MAX_SENTENCE_LENGTH, file)!= NULL) {
        int length = strlen(sentences[sentence_count].text);
        if (length < MIN_SENTENCE_LENGTH) {
            printf("Warning: Ignoring short sentence: \"%s\"\n", sentences[sentence_count].text);
        } else {
            sentences[sentence_count].length = length;
            sentence_count++;
        }
    }

    fclose(file);
    *num_sentences = sentence_count;
}

void summarize_sentences(Sentence sentences[], int num_sentences, int max_summary_length, char *summary) {
    int summary_length = 0;
    int sentence_index = 0;

    for (int i = 0; i < num_sentences; i++) {
        if (sentences[i].length > MIN_SENTENCE_LENGTH) {
            if (summary_length + sentences[i].length + 1 <= max_summary_length) {
                strcat(summary, sentences[i].text);
                summary_length += sentences[i].length;
            } else {
                break;
            }
        }
    }
}

int main() {
    Sentence sentences[MAX_SENTENCES];
    int num_sentences = 0;

    read_sentences(sentences, &num_sentences);

    char summary[MAX_SENTENCE_LENGTH];
    summarize_sentences(sentences, num_sentences, MAX_SENTENCE_LENGTH, summary);

    printf("Summary:\n%s\n", summary);

    return 0;
}