//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: medieval
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_SENTENCE_LENGTH 200
#define MAX_SENTENCES 1000
#define MAX_WORDS 10000

typedef struct {
    char word[MAX_SENTENCE_LENGTH];
    int count;
} WordFrequency;

void initialize_word_frequency(WordFrequency *word_frequency) {
    memset(word_frequency, 0, sizeof(WordFrequency));
}

void print_word_frequency(WordFrequency *word_frequency) {
    printf("Word\tFrequency\n");
    for (int i = 0; i < MAX_WORDS; i++) {
        if (word_frequency[i].count > 0) {
            printf("%s\t%d\n", word_frequency[i].word, word_frequency[i].count);
        }
    }
}

void update_word_frequency(WordFrequency *word_frequency, char *word) {
    int index = hash(word);
    if (index >= 0 && index < MAX_WORDS) {
        word_frequency[index].count++;
    }
}

int hash(char *word) {
    int sum = 0;
    for (int i = 0; i < strlen(word); i++) {
        sum += word[i];
    }
    return sum % MAX_WORDS;
}

void summarize_text(char *text, int num_sentences, WordFrequency *word_frequency) {
    char *sentence = strtok(text, ".");
    int sentence_count = 0;
    while (sentence!= NULL) {
        if (sentence_count >= num_sentences) {
            break;
        }
        char *word = strtok(sentence, " ");
        while (word!= NULL) {
            update_word_frequency(word_frequency, word);
            word = strtok(NULL, " ");
        }
        sentence_count++;
        sentence = strtok(NULL, ".");
    }
}

int main() {
    char text[MAX_SENTENCE_LENGTH * MAX_SENTENCES];
    WordFrequency word_frequency[MAX_WORDS];

    printf("Enter the text to summarize: ");
    fgets(text, MAX_SENTENCE_LENGTH * MAX_SENTENCES, stdin);

    int num_sentences = 0;
    char *sentence = strtok(text, ".");
    while (sentence!= NULL) {
        num_sentences++;
        sentence = strtok(NULL, ".");
    }

    initialize_word_frequency(word_frequency);
    summarize_text(text, num_sentences, word_frequency);

    print_word_frequency(word_frequency);

    return 0;
}