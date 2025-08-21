//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to generate a random sentence
void generateSentence(char* sentence) {
    const char* words[] = {"The", "quick", "brown", "fox", "jumps", "over", "the", "lazy", "dog", "."};
    int i = rand() % 10;
    strcpy(sentence, words[i]);
}

// Function to check if the typed sentence is correct
int checkSentence(char* typed, char* correct) {
    int len = strlen(typed);
    int correctLen = strlen(correct);

    if (len!= correctLen)
        return 0;

    for (int i = 0; i < len; i++) {
        if (typed[i]!= correct[i])
            return 0;
    }

    return 1;
}

int main() {
    srand(time(NULL));

    char sentence[100];
    generateSentence(sentence);

    printf("Welcome to Sherlock Holmes' Typing Speed Test!\n");
    printf("Please type the following sentence: %s\n", sentence);

    char typed[100];
    fgets(typed, 100, stdin);

    int score = 0;
    int totalWords = 0;
    int correctWords = 0;

    char* word = strtok(typed, " ");
    while (word!= NULL) {
        totalWords++;

        if (checkSentence(word, sentence)) {
            correctWords++;
            score++;
        }

        word = strtok(NULL, " ");
    }

    printf("You scored %d out of %d words correctly.\n", correctWords, totalWords);

    return 0;
}