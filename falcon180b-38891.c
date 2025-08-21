//Falcon-180B DATASET v1.0 Category: Educational ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LEN 100
#define MAX_SENTENCE_LEN 1000
#define MAX_LINE_LEN 10000

int count_words(char *sentence);
int count_sentences(char *line);
int count_paragraphs(char *text);

int main() {
    char text[MAX_LINE_LEN];
    char line[MAX_LINE_LEN];
    char sentence[MAX_SENTENCE_LEN];
    int num_words, num_sentences, num_paragraphs;

    printf("Enter the text:\n");
    fgets(text, MAX_LINE_LEN, stdin);

    num_paragraphs = count_paragraphs(text);
    num_sentences = count_sentences(text);
    num_words = count_words(text);

    printf("Number of paragraphs: %d\n", num_paragraphs);
    printf("Number of sentences: %d\n", num_sentences);
    printf("Number of words: %d\n", num_words);

    return 0;
}

int count_words(char *sentence) {
    int count = 0;
    char *word;

    word = strtok(sentence, " ");
    while (word!= NULL) {
        count++;
        word = strtok(NULL, " ");
    }

    return count;
}

int count_sentences(char *line) {
    int count = 0;
    char *sentence;

    sentence = strtok(line, ".");
    while (sentence!= NULL) {
        count++;
        sentence = strtok(NULL, ".");
    }

    return count;
}

int count_paragraphs(char *text) {
    int count = 0;
    char *paragraph;

    paragraph = strtok(text, "\n\n");
    while (paragraph!= NULL) {
        count++;
        paragraph = strtok(NULL, "\n\n");
    }

    return count;
}