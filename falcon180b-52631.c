//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: protected
#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LENGTH 50
#define MAX_SENTENCE_LENGTH 100
#define MAX_SENTENCES 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void initWords(WordCount words[]) {
    for (int i = 0; i < MAX_WORD_LENGTH; i++) {
        words[i].word[i] = '\0';
        words[i].count = 0;
    }
}

int isWord(char c) {
    return isalpha(c);
}

int isSpace(char c) {
    return isspace(c);
}

int isPunctuation(char c) {
    return!isalpha(c) &&!isspace(c);
}

void countWords(char sentence[], WordCount words[]) {
    char *token = strtok(sentence, " ");
    while (token!= NULL) {
        int wordIndex = 0;
        while (isalpha(token[0]) && wordIndex < MAX_WORD_LENGTH) {
            strncat(words[wordIndex].word, token, 1);
            wordIndex++;
            token++;
        }
        words[wordIndex - 1].count++;
        token = strtok(NULL, " ");
    }
}

void printWords(WordCount words[]) {
    for (int i = 0; i < MAX_WORD_LENGTH; i++) {
        if (words[i].count > 0) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }
}

int main() {
    char sentence[MAX_SENTENCE_LENGTH];
    WordCount words[MAX_WORD_LENGTH];
    initWords(words);
    
    int numSentences = 0;
    while (numSentences < MAX_SENTENCES) {
        printf("Enter a sentence (or type 'exit' to quit): ");
        fgets(sentence, MAX_SENTENCE_LENGTH, stdin);
        if (strcmp(sentence, "exit") == 0) {
            break;
        }
        countWords(sentence, words);
        numSentences++;
    }
    
    printf("\nWord count:\n");
    printWords(words);
    
    return 0;
}