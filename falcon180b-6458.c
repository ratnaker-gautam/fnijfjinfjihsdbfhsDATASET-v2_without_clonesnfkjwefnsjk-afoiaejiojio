//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCE_LENGTH 1024
#define MAX_SENTENCES 1000
#define MIN_SENTENCE_LENGTH 5

typedef struct {
    char text[MAX_SENTENCE_LENGTH];
    int length;
} Sentence;

void read_file(FILE *file, Sentence sentences[], int *num_sentences) {
    char buffer[MAX_SENTENCE_LENGTH];
    int sentence_index = 0;
    while (fgets(buffer, MAX_SENTENCE_LENGTH, file)!= NULL) {
        int length = strlen(buffer);
        if (length < MIN_SENTENCE_LENGTH) {
            continue;
        }
        sentences[sentence_index].length = length;
        strncpy(sentences[sentence_index].text, buffer, MAX_SENTENCE_LENGTH);
        (*num_sentences)++;
        sentence_index++;
    }
}

void calculate_sentence_frequencies(Sentence sentences[], int num_sentences, int word_counts[]) {
    for (int i = 0; i < num_sentences; i++) {
        char *sentence = sentences[i].text;
        char *word = strtok(sentence, " ");
        while (word!= NULL) {
            int index = tolower(word[0]) - 'a';
            word_counts[index]++;
            word = strtok(NULL, " ");
        }
    }
}

void print_word_frequencies(int word_counts[], int num_words) {
    for (int i = 0; i < num_words; i++) {
        printf("%c: %d\n", i + 'a', word_counts[i]);
    }
}

int main() {
    FILE *file;
    Sentence sentences[MAX_SENTENCES];
    int num_sentences = 0;
    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }
    read_file(file, sentences, &num_sentences);
    fclose(file);

    int word_counts[26] = {0};
    calculate_sentence_frequencies(sentences, num_sentences, word_counts);

    printf("Word frequencies:\n");
    print_word_frequencies(word_counts, 26);

    return 0;
}