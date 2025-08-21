//GPT-4o-mini DATASET v1.0 Category: Educational ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LENGTH 100
#define MAX_WORDS 100
#define MAX_GUESSES 6

void print_welcome() {
    printf("********************************\n");
    printf("*      Welcome to Hangman!     *\n");
    printf("********************************\n\n");
    printf("Try to guess the word or phrase, letter by letter.\n");
    printf("You have %d incorrect guesses before you lose.\n", MAX_GUESSES);
    printf("\n");
}

void load_words(char words[MAX_WORDS][MAX_LENGTH], int *word_count) {
    FILE *file = fopen("words.txt", "r");
    if (file == NULL) {
        perror("Could not open words.txt");
        exit(EXIT_FAILURE);
    }

    *word_count = 0;
    while (fgets(words[*word_count], MAX_LENGTH, file) && *word_count < MAX_WORDS) {
        // Remove newline character from each word
        words[*word_count][strcspn(words[*word_count], "\n")] = 0;
        (*word_count)++;
    }

    fclose(file);
}

void select_random_word(char word[MAX_LENGTH], char words[MAX_WORDS][MAX_LENGTH], int word_count) {
    srand(time(NULL));
    int random_index = rand() % word_count;
    strcpy(word, words[random_index]);
}

void print_current_state(const char *guessed_word, const char *wrong_guesses, int remaining_guesses) {
    int len = strlen(guessed_word);
    printf("Word: ");
    for (int i = 0; i < len; i++) {
        if (guessed_word[i] == '_' || guessed_word[i] == ' ') {
            printf("_ ");
        } else {
            printf("%c ", guessed_word[i]);
        }
    }
    printf("\nWrong guesses: %s\n", wrong_guesses);
    printf("Remaining guesses: %d\n", remaining_guesses);
}

int update_guessed_word(char *guessed_word, const char *word, char guess) {
    int found = 0;
    for (int i = 0; word[i] != '\0'; i++) {
        if (word[i] == guess) {
            guessed_word[i] = guess;
            found = 1;
        }
    }
    return found;
}

int main() {
    char words[MAX_WORDS][MAX_LENGTH];
    char word[MAX_LENGTH];
    char guessed_word[MAX_LENGTH];
    char wrong_guesses[MAX_LENGTH] = "";
    int word_count = 0;
    int remaining_guesses = MAX_GUESSES;

    print_welcome();
    load_words(words, &word_count);
    
    select_random_word(word, words, word_count);
    int word_length = strlen(word);
    
    // Initialize the guessed word with underscores
    for (int i = 0; i < word_length; i++) {
        if (word[i] == ' ') {
            guessed_word[i] = ' ';
        } else {
            guessed_word[i] = '_';
        }
    }
    guessed_word[word_length] = '\0'; // Null-terminate the string

    while (remaining_guesses > 0) {
        print_current_state(guessed_word, wrong_guesses, remaining_guesses);
        char guess;
        printf("Enter a letter: ");
        scanf(" %c", &guess);

        // Convert to lowercase for comparison
        guess = tolower(guess);

        if (strchr(wrong_guesses, guess) || strchr(guessed_word, guess)) {
            printf("You've already guessed that letter. Try again.\n\n");
            continue;
        }

        if (!update_guessed_word(guessed_word, word, guess)) {
            // Wrong guess
            wrong_guesses[strlen(wrong_guesses)] = guess;
            wrong_guesses[strlen(wrong_guesses) + 1] = '\0'; // Null-terminate
            remaining_guesses--;
            printf("Wrong guess!\n\n");
        }

        // Check if the word has been completely guessed
        if (strcmp(guessed_word, word) == 0) {
            printf("Congratulations! You won! The word was: %s\n", word);
            break;
        }
    }

    if (remaining_guesses == 0) {
        printf("You lost! The word was: %s\n", word);
    }

    return 0;
}