//Falcon-180B DATASET v1.0 Category: Game ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20

char word_list[MAX_WORDS][MAX_WORD_LENGTH];
int num_words;

void load_words(char *filename) {
    FILE *fp;
    char line[MAX_WORD_LENGTH];
    char word[MAX_WORD_LENGTH];
    int i = 0;

    fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: could not open file '%s'\n", filename);
        exit(1);
    }

    while (fgets(line, MAX_WORD_LENGTH, fp)!= NULL) {
        int j = 0;
        while (isspace(line[j])) {
            j++;
        }
        strcpy(word, line + j);
        strcpy(word_list[i], word);
        i++;
        if (i >= MAX_WORDS) {
            break;
        }
    }

    num_words = i;
    fclose(fp);
}

void play_game(void) {
    int score = 0;
    int lives = 3;
    int level = 1;
    int i, j;
    char word[MAX_WORD_LENGTH];
    char guess[MAX_WORD_LENGTH];
    char *correct_guess;
    int num_guesses = 0;

    printf("Welcome to the Word Game!\n");
    printf("You have %d lives and %d seconds to guess each word.\n", lives, 10);

    for (i = 0; i < num_words; i++) {
        printf("\nLevel %d, Word %d:\n", level, i+1);
        for (j = 0; j < strlen(word_list[i]); j++) {
            printf("_ ");
        }
        printf("\n");

        correct_guess = word_list[i];
        num_guesses = 0;

        while (strlen(guess) < strlen(correct_guess)) {
            printf("Guess (%d guesses left): ", 10 - num_guesses);
            scanf("%s", guess);
            num_guesses++;

            if (strcmp(guess, correct_guess) == 0) {
                printf("Correct!\n");
                score += 10;
            } else if (strstr(correct_guess, guess)!= NULL) {
                printf("Partial match.\n");
            } else {
                printf("Incorrect.\n");
            }
        }

        if (strcmp(guess, correct_guess)!= 0) {
            lives--;
        }

        if (lives == 0) {
            printf("Game over! Your score is %d.\n", score);
            exit(0);
        }

        if (i == num_words - 1) {
            level++;
            num_words = 0;
        }
    }

    printf("Congratulations! You have completed all levels.\n");
    printf("Your final score is %d.\n", score);
}

int main(int argc, char *argv[]) {
    srand(time(NULL));

    if (argc < 2) {
        printf("Usage: %s <word_file>\n", argv[0]);
        exit(1);
    }

    load_words(argv[1]);
    play_game();

    return 0;
}