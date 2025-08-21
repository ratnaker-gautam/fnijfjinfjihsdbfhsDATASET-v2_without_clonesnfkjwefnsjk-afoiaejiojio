//Gemma-7B DATASET v1.0 Category: Intrusion detection system ; Style: relaxed
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_WORDS 10
#define MAX_SENTENCE_LENGTH 200

typedef struct {
    char **words;
    int num_words;
    char sentence[MAX_SENTENCE_LENGTH];
} TextSample;

TextSample samples[MAX_WORDS];

void analyze_text(char *text) {
    int i, j, k, word_num = 0;
    char **words = malloc(MAX_WORDS * sizeof(char *));
    samples[word_num].words = words;

    // Tokenize the text into words
    char *sentence = strdup(text);
    char *word = strtok(sentence, " ");
    while (word) {
        samples[word_num].words[word_num] = strdup(word);
        word_num++;
        word = strtok(NULL, " ");
    }

    samples[word_num].num_words = word_num;
    samples[word_num].sentence[0] = '\0';
    strcpy(samples[word_num].sentence, text);
}

int main() {
    char text[] = "This is a sample text. It has many words and sentences.";
    analyze_text(text);

    for (int i = 0; i < MAX_WORDS; i++) {
        if (samples[i].num_words) {
            printf("Text sample %d:\n", i + 1);
            printf("  Words: ");
            for (int j = 0; j < samples[i].num_words; j++) {
                printf("%s ", samples[i].words[j]);
            }
            printf("\n  Sentence: %s\n\n", samples[i].sentence);
        }
    }

    return 0;
}