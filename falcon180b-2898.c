//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_SENTENCE_LENGTH 1000

// Function to count the number of words in a sentence
int countWords(char sentence[]) {
    int wordCount = 0;
    char word[MAX_WORD_LENGTH];

    // Remove leading and trailing spaces
    while (isspace(*sentence)) {
        sentence++;
    }
    while (*sentence!= '\0' &&!isspace(*sentence)) {
        strncpy(word, sentence, MAX_WORD_LENGTH);
        word[MAX_WORD_LENGTH - 1] = '\0';
        wordCount++;
        while (*sentence!= '\0' && isspace(*sentence)) {
            sentence++;
        }
    }

    return wordCount;
}

// Function to count the number of sentences in a paragraph
int countSentences(char paragraph[]) {
    int sentenceCount = 0;
    char sentence[MAX_SENTENCE_LENGTH];

    // Remove leading and trailing spaces
    while (isspace(*paragraph)) {
        paragraph++;
    }
    while (*paragraph!= '\0') {
        strncpy(sentence, paragraph, MAX_SENTENCE_LENGTH);
        sentence[MAX_SENTENCE_LENGTH - 1] = '\0';
        if (countWords(sentence) > 0) {
            sentenceCount++;
        }
        while (*paragraph!= '\0' && isspace(*paragraph)) {
            paragraph++;
        }
    }

    return sentenceCount;
}

// Function to count the number of paragraphs in a text
int countParagraphs(char text[]) {
    int paragraphCount = 0;
    char paragraph[MAX_SENTENCE_LENGTH];

    // Remove leading and trailing spaces
    while (isspace(*text)) {
        text++;
    }
    while (*text!= '\0') {
        strncpy(paragraph, text, MAX_SENTENCE_LENGTH);
        paragraph[MAX_SENTENCE_LENGTH - 1] = '\0';
        if (countSentences(paragraph) > 0) {
            paragraphCount++;
        }
        while (*text!= '\0' && isspace(*text)) {
            text++;
        }
    }

    return paragraphCount;
}

int main() {
    char text[MAX_SENTENCE_LENGTH];
    printf("Enter the text to be analyzed: ");
    fgets(text, MAX_SENTENCE_LENGTH, stdin);

    int wordCount = countWords(text);
    int sentenceCount = countSentences(text);
    int paragraphCount = countParagraphs(text);

    printf("The text contains %d words, %d sentences, and %d paragraphs.\n", wordCount, sentenceCount, paragraphCount);

    return 0;
}