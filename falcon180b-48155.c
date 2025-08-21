//Falcon-180B DATASET v1.0 Category: Educational ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_SENTENCE_LENGTH 1000

char *remove_punctuation(char *sentence);
int count_words(char *sentence);
int count_sentences(char *text);
int count_paragraphs(char *text);

int main() {
    char text[MAX_SENTENCE_LENGTH];
    char sentence[MAX_WORD_LENGTH];

    printf("Enter a paragraph of text: ");
    fgets(text, MAX_SENTENCE_LENGTH, stdin);

    int num_sentences = count_sentences(text);
    int num_paragraphs = count_paragraphs(text);
    int num_words = count_words(text);

    printf("Number of sentences: %d\n", num_sentences);
    printf("Number of paragraphs: %d\n", num_paragraphs);
    printf("Number of words: %d\n", num_words);

    return 0;
}

char *remove_punctuation(char *sentence) {
    int i, j;
    for (i = 0, j = 0; sentence[i]!= '\0'; i++) {
        if (!isspace(sentence[i]) &&!ispunct(sentence[i])) {
            sentence[j++] = tolower(sentence[i]);
        }
    }
    sentence[j] = '\0';
    return sentence;
}

int count_words(char *sentence) {
    int count = 0;
    char *word = strtok(sentence, " ");
    while (word!= NULL) {
        count++;
        word = strtok(NULL, " ");
    }
    return count;
}

int count_sentences(char *text) {
    int count = 0;
    char *sentence = strtok(text, ".");
    while (sentence!= NULL) {
        count++;
        sentence = strtok(NULL, ".");
    }
    return count;
}

int count_paragraphs(char *text) {
    int count = 0;
    char *paragraph = strtok(text, "\n\n");
    while (paragraph!= NULL) {
        count++;
        paragraph = strtok(NULL, "\n\n");
    }
    return count;
}