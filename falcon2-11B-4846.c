//Falcon2-11B DATASET v1.0 Category: Text Summarizer ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 100
#define MAX_SENTENCES 10

int main() {
    char text[MAX_LENGTH];
    char sentences[MAX_SENTENCES][MAX_LENGTH];
    int sentence_count = 0;
    int max_sentence_length = 0;

    printf("Enter a text: ");
    fgets(text, MAX_LENGTH, stdin);
    text[strcspn(text, "\n")] = '\0';

    while (fgets(sentences[sentence_count++], MAX_LENGTH, stdin)!= NULL) {
        sentences[sentence_count - 1][strcspn(sentences[sentence_count - 1], "\n")] = '\0';
        if (strlen(sentences[sentence_count - 1]) > max_sentence_length) {
            max_sentence_length = strlen(sentences[sentence_count - 1]);
        }
    }

    int i = 0;
    int j = 0;
    int k = 0;
    int max_freq = 0;
    int freq[MAX_SENTENCES] = {0};

    while (i < sentence_count) {
        freq[k++] = 1;
        while (j < sentence_count && freq[k-1] == 1) {
            if (strlen(sentences[j]) > max_freq) {
                max_freq = strlen(sentences[j]);
            }
            freq[k++] = 1;
            j++;
        }
        i++;
    }

    int start = 0;
    int end = 0;
    int count = 0;
    int total_sentences = sentence_count;
    int num_sentences = 0;

    while (count < MAX_SENTENCES) {
        if (freq[count] > num_sentences / total_sentences) {
            start = num_sentences - 1;
            end = num_sentences;
            num_sentences++;
            count++;
        } else {
            start = num_sentences - 1;
            end = num_sentences - 1 - freq[count];
            num_sentences++;
            count++;
        }
    }

    printf("Summary:\n");
    for (int i = 0; i < num_sentences; i++) {
        printf("%s\n", sentences[start + i]);
    }

    return 0;
}