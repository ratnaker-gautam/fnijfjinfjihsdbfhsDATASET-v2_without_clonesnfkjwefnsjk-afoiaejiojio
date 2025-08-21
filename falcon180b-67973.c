//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STRING_LENGTH 1000

// function prototypes
int count_words(char* str);
int count_sentences(char* str);
int count_paragraphs(char* str);

int main() {
    char input_string[MAX_STRING_LENGTH];
    int num_words, num_sentences, num_paragraphs;

    // prompt the user to input a string
    printf("Enter a string: ");
    fgets(input_string, MAX_STRING_LENGTH, stdin);

    // count the number of words, sentences, and paragraphs in the input string
    num_words = count_words(input_string);
    num_sentences = count_sentences(input_string);
    num_paragraphs = count_paragraphs(input_string);

    // print the results
    printf("Number of words: %d\n", num_words);
    printf("Number of sentences: %d\n", num_sentences);
    printf("Number of paragraphs: %d\n", num_paragraphs);

    return 0;
}

// function to count the number of words in a string
int count_words(char* str) {
    int count = 0;
    char* word = strtok(str, " \n\t\r\f\v");
    while (word!= NULL) {
        count++;
        word = strtok(NULL, " \n\t\r\f\v");
    }
    return count;
}

// function to count the number of sentences in a string
int count_sentences(char* str) {
    int count = 0;
    char* sentence = strtok(str, ".?!");
    while (sentence!= NULL) {
        count++;
        sentence = strtok(NULL, ".?!");
    }
    return count;
}

// function to count the number of paragraphs in a string
int count_paragraphs(char* str) {
    int count = 0;
    char* paragraph = strtok(str, "\n");
    while (paragraph!= NULL) {
        count++;
        paragraph = strtok(NULL, "\n");
    }
    return count;
}