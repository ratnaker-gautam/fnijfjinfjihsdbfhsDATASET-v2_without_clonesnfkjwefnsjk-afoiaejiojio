//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SENTENCE_LENGTH 100
#define VOCABULARY_SIZE 100
#define ALIEN_VOCABULARY_SIZE 26

typedef struct {
    char english[MAX_SENTENCE_LENGTH];
    char alien[MAX_SENTENCE_LENGTH];
} sentence;

sentence vocabulary[VOCABULARY_SIZE];
char alien_vocabulary[ALIEN_VOCABULARY_SIZE] = "abcdefghijklmnopqrstuvwxyz";

void generate_vocabulary() {
    int i;
    for (i = 0; i < VOCABULARY_SIZE; i++) {
        sprintf(vocabulary[i].english, "sentence %d", i+1);
        int j;
        for (j = 0; j < strlen(vocabulary[i].english); j++) {
            vocabulary[i].alien[j] = alien_vocabulary[rand() % ALIEN_VOCABULARY_SIZE];
        }
        vocabulary[i].alien[strlen(vocabulary[i].english)] = '\0';
    }
}

void translate_sentence(char* input) {
    int i;
    for (i = 0; i < VOCABULARY_SIZE; i++) {
        if (strcmp(input, vocabulary[i].english) == 0) {
            printf("Alien: %s\n", vocabulary[i].alien);
            return;
        }
    }
    printf("Alien: I'm sorry, I don't understand.\n");
}

int main() {
    srand(time(NULL));
    generate_vocabulary();
    char input[MAX_SENTENCE_LENGTH];
    while (1) {
        printf("Enter a sentence: ");
        fgets(input, MAX_SENTENCE_LENGTH, stdin);
        translate_sentence(input);
    }
    return 0;
}