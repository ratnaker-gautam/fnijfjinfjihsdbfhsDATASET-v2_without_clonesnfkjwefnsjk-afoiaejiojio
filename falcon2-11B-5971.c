//Falcon2-11B DATASET v1.0 Category: Text Summarizer ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 10000
#define MAX_NUM_SENTENCES 1000

typedef struct {
    int frequency;
    char* sentence;
} Sentence;

int main(int argc, char* argv[]) {
    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE* file = fopen(argv[1], "r");
    if (file == NULL) {
        fprintf(stderr, "Error opening file: %s\n", argv[1]);
        return 1;
    }

    char sentence[MAX_LENGTH];
    char* word = NULL;
    int word_count = 0;
    int sentence_count = 0;
    Sentence sentences[MAX_NUM_SENTENCES];
    int num_sentences = 0;

    while (fgets(sentence, MAX_LENGTH, file)) {
        word = strtok(sentence, " \n\r\t");
        while (word!= NULL) {
            if (strlen(word) > 0) {
                if (word_count == 0) {
                    word_count++;
                    sentences[num_sentences].sentence = strdup(word);
                    sentences[num_sentences].frequency = 1;
                    num_sentences++;
                } else if (strcmp(word, sentences[word_count - 1].sentence) == 0) {
                    sentences[word_count - 1].frequency++;
                } else {
                    word_count++;
                    sentences[num_sentences].sentence = strdup(word);
                    sentences[num_sentences].frequency = 1;
                    num_sentences++;
                }
            }
            word = strtok(NULL, " \n\r\t");
        }
        sentence_count++;
    }

    fclose(file);

    for (int i = 0; i < num_sentences; i++) {
        if (sentences[i].frequency == 0) {
            num_sentences--;
        }
    }

    printf("Number of sentences in the file: %d\n", sentence_count);
    printf("Number of unique sentences: %d\n", num_sentences);

    for (int i = 0; i < num_sentences; i++) {
        if (sentences[i].frequency > 0) {
            printf("%d. %s\n", i + 1, sentences[i].sentence);
        }
    }

    return 0;
}