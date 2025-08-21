//Falcon-180B DATASET v1.0 Category: Game ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>

#define MAX_WORDS 100
#define WORD_LENGTH 10

char words[MAX_WORDS][WORD_LENGTH+1];
int num_words = 0;

void generate_word() {
    char word[WORD_LENGTH+1];
    int i;
    for (i = 0; i < WORD_LENGTH; i++) {
        word[i] = tolower(rand() % 26 + 'a');
    }
    word[WORD_LENGTH] = '\0';
    int j;
    for (j = 0; j < num_words; j++) {
        if (strcmp(word, words[j]) == 0) {
            i--;
            break;
        }
    }
    while (i < WORD_LENGTH) {
        word[i] = tolower(rand() % 26 + 'a');
        i++;
    }
    strcpy(words[num_words], word);
    num_words++;
}

void print_word(int index) {
    int i;
    for (i = 0; i < WORD_LENGTH; i++) {
        printf("%c", words[index][i]);
    }
    printf(" ");
}

int main() {
    srand(time(NULL));
    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        generate_word();
    }
    int score = 0;
    int lives = 3;
    char input[100];
    while (lives > 0 && num_words > 0) {
        printf("Enter a word: ");
        scanf("%s", input);
        int correct_guesses = 0;
        int j;
        for (j = 0; j < num_words; j++) {
            if (strcmp(input, words[j]) == 0) {
                correct_guesses++;
                break;
            }
        }
        if (correct_guesses == 0) {
            printf("Incorrect guess!\n");
            lives--;
        } else {
            printf("Correct guess!\n");
            score++;
            num_words--;
        }
    }
    printf("Game over!\n");
    printf("Your score is %d.\n", score);
    return 0;
}