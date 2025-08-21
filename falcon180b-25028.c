//Falcon-180B DATASET v1.0 Category: Text processing ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100

int count_words(char* text);
int count_sentences(char* text);
int count_paragraphs(char* text);

int main() {
    char text[1000];
    printf("Enter a block of text: ");
    fgets(text, sizeof(text), stdin);

    int num_words = count_words(text);
    int num_sentences = count_sentences(text);
    int num_paragraphs = count_paragraphs(text);

    printf("Number of words: %d\n", num_words);
    printf("Number of sentences: %d\n", num_sentences);
    printf("Number of paragraphs: %d\n", num_paragraphs);

    return 0;
}

int count_words(char* text) {
    int count = 0;
    char* word = strtok(text, " ");
    while (word!= NULL) {
        count++;
        word = strtok(NULL, " ");
    }
    return count;
}

int count_sentences(char* text) {
    int count = 0;
    char* word = strtok(text, ".");
    while (word!= NULL) {
        count++;
        word = strtok(NULL, ".");
    }
    return count;
}

int count_paragraphs(char* text) {
    int count = 0;
    char* word = strtok(text, "\n");
    while (word!= NULL) {
        count++;
        word = strtok(NULL, "\n");
    }
    return count;
}