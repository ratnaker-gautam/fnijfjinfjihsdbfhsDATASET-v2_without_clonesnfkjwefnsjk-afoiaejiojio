//Falcon-180B DATASET v1.0 Category: Game ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

int main() {
    char *words[MAX_WORDS];
    int num_words = 0;
    char word[MAX_WORD_LENGTH];
    int word_length;
    int i, j;
    int correct_guesses = 0;
    int wrong_guesses = 0;
    int max_wrong_guesses = 6;
    srand(time(NULL));
    for (i = 0; i < MAX_WORDS; i++) {
        words[i] = (char *) malloc(MAX_WORD_LENGTH * sizeof(char));
    }
    FILE *dictionary = fopen("dictionary.txt", "r");
    if (dictionary == NULL) {
        printf("Error opening dictionary file.\n");
        return 1;
    }
    char line[MAX_WORD_LENGTH];
    while (fscanf(dictionary, "%s", line)!= EOF) {
        if (num_words >= MAX_WORDS) {
            break;
        }
        strcpy(words[num_words], line);
        num_words++;
    }
    fclose(dictionary);
    printf("Welcome to the Hangman game!\n");
    printf("I am thinking of a word that is %d letters long.\n", strlen(words[rand() % num_words]));
    for (i = 0; i < strlen(words[rand() % num_words]); i++) {
        word[i] = '_';
    }
    printf("Guesses remaining: %d\n", max_wrong_guesses);
    while (correct_guesses < strlen(words[rand() % num_words]) && wrong_guesses < max_wrong_guesses) {
        printf("Current word: ");
        for (i = 0; i < strlen(words[rand() % num_words]); i++) {
            if (word[i] == words[rand() % num_words][i]) {
                printf("%c", words[rand() % num_words][i]);
            } else {
                printf("%c", word[i]);
            }
        }
        printf("\n");
        printf("Guesses remaining: %d\n", max_wrong_guesses - wrong_guesses);
        char guess;
        scanf(" %c", &guess);
        if (guess == '\n') {
            continue;
        }
        for (i = 0; i < strlen(words[rand() % num_words]); i++) {
            if (guess == words[rand() % num_words][i]) {
                word[i] = guess;
                correct_guesses++;
            }
        }
        if (guess!= words[rand() % num_words][rand() % strlen(words[rand() % num_words])]) {
            wrong_guesses++;
        }
    }
    if (correct_guesses == strlen(words[rand() % num_words])) {
        printf("Congratulations, you win!\n");
    } else {
        printf("Sorry, you lose. The correct word was %s.\n", words[rand() % num_words]);
    }
    for (i = 0; i < num_words; i++) {
        free(words[i]);
    }
    return 0;
}