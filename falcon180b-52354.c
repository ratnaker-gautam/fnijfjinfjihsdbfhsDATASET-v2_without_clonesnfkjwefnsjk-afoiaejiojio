//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SENTENCE_LENGTH 100
#define MAX_SENTENCES 1000

typedef struct {
    char sentence[MAX_SENTENCE_LENGTH];
    int length;
} Sentence;

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open file %s\n", argv[1]);
        return 1;
    }

    int num_sentences = 0;
    Sentence sentences[MAX_SENTENCES];
    char line[MAX_SENTENCE_LENGTH];

    while (fgets(line, MAX_SENTENCE_LENGTH, file)!= NULL) {
        if (num_sentences >= MAX_SENTENCES) {
            printf("Error: Maximum number of sentences reached\n");
            break;
        }

        int length = strlen(line);
        if (length > MAX_SENTENCE_LENGTH - 1) {
            printf("Error: Sentence too long\n");
            break;
        }

        strcpy(sentences[num_sentences].sentence, line);
        sentences[num_sentences].length = length;
        num_sentences++;
    }

    fclose(file);

    if (num_sentences == 0) {
        printf("Error: No sentences found in file\n");
        return 1;
    }

    int longest_sentence_index = 0;
    for (int i = 1; i < num_sentences; i++) {
        if (sentences[i].length > sentences[longest_sentence_index].length) {
            longest_sentence_index = i;
        }
    }

    printf("Longest sentence: %s (%d characters)\n", sentences[longest_sentence_index].sentence, sentences[longest_sentence_index].length);

    return 0;
}