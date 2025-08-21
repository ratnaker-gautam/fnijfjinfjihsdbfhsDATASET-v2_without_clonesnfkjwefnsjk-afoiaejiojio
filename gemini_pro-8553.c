//GEMINI-pro DATASET v1.0 Category: Game ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* the number of words to be guessed */
#define NUM_WORDS 10

/* the maximum length of a word to be guessed */
#define MAX_WORD_LEN 10

/* the guesses taken by the player */
int guesses;

/* the letters to guess */
char letters[MAX_WORD_LEN];

/* a boolean function to check if a letter has been guessed */
int guessed(char letter) {
    for (int i = 0; i < guesses; i++) {
        if (letter == letters[i]) {
            return 1;
        }
    }
    return 0;
}

/* a function to get a word from a dictionary and copy it to the 'word' parameter */
void get_word(char *word) {
    FILE *dictionary = fopen("dictionary.txt", "r");
    if (dictionary == NULL) {
        perror("Error opening dictionary");
        exit(1);
    }

    int word_index = rand() % NUM_WORDS;
    for (int i = 0; i < word_index; i++) {
        fgets(word, MAX_WORD_LEN, dictionary);
    }
    fgets(word, MAX_WORD_LEN, dictionary);
    fclose(dictionary);
}

/* a function to display the game board with the letters guessed and the letters remaining to be guessed */
void display_board() {
    printf("Letters guessed: ");
    for (int i = 0; i < guesses; i++) {
        printf("%c ", letters[i]);
    }
    printf("\n");

    printf("Letters remaining: ");
    for (int i = 'a'; i <= 'z'; i++) {
        if (!guessed(i)) {
            printf("%c ", i);
        }
    }
    printf("\n");
}

/* a function to get a letter from the player */
char get_letter() {
    char letter;
    printf("Guess a letter: ");
    scanf(" %c", &letter);
    return letter;
}

/* a function to check if the player has won the game */
int won(char *word) {
    for (int i = 0; i < strlen(word); i++) {
        if (!guessed(word[i])) {
            return 0;
        }
    }
    return 1;
}

/* a function to play the game */
void play() {
    char word[MAX_WORD_LEN];
    get_word(word);

    while (!won(word)) {
        display_board();
        char letter = get_letter();
        if (!guessed(letter)) {
            letters[guesses++] = letter;
        }
    }

    printf("You win!\n");
}

int main() {
    srand(time(NULL));
    play();
    return 0;
}