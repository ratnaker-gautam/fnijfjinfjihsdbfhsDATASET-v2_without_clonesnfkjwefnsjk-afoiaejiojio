//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 10
#define MAX_DOCUMENT_LENGTH 1000
#define STOP_WORDS_LENGTH 20

// List of stop words
char* stop_words[] = {"a", "an", "the", "and", "or", "but", "in", "on", "at", "to", "from", "with", "by", "for", "of", "off", "over", "under", "above", "below", "around", "into", "through", "during", "before", "after", "since", "until", "because", "although", "while", "when", "where", "who", "whom", "whose", "which", "what", "why", "how"};

int isStopWord(char* word) {
    int i;
    for (i = 0; i < STOP_WORDS_LENGTH; i++) {
        if (strcmp(word, stop_words[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

int isValidWord(char* word) {
    int i;
    for (i = 0; i < strlen(word); i++) {
        if (!isalpha(word[i])) {
            return 0;
        }
    }
    return 1;
}

int countWords(char* document) {
    int count = 0;
    char* word;
    char* token = strtok(document, ",.?!;:");
    while (token!= NULL) {
        if (isValidWord(token)) {
            if (!isStopWord(token)) {
                count++;
            }
        }
        token = strtok(NULL, ",.?!;:");
    }
    return count;
}

int main() {
    char document[MAX_DOCUMENT_LENGTH];
    printf("Enter a document: ");
    fgets(document, MAX_DOCUMENT_LENGTH, stdin);
    int wordCount = countWords(document);
    printf("Word count: %d\n", wordCount);
    return 0;
}