//GPT-4o-mini DATASET v1.0 Category: Game ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define MAX_WORDS 50
#define MAX_WORD_LENGTH 20
#define MAX_GUESSES 6

void load_words(char words[MAX_WORDS][MAX_WORD_LENGTH], int *count) {
    // Load a hardcoded list of words for the game
    const char *temp_words[] = {"banana", "apple", "orange", "grape", "peach", 
                                "melon", "kiwi", "berry", "cherry", "mango"};
    *count = sizeof(temp_words) / sizeof(temp_words[0]);

    for(int i = 0; i < *count; i++) {
        snprintf(words[i], MAX_WORD_LENGTH, "%s", temp_words[i]);
    }
}

void display_word(char word[], bool guessed[]) {
    printf("Current word: ");
    for(int i = 0; word[i] != '\0'; i++) {
        if(guessed[i]) {
            printf("%c ", word[i]);
        } else {
            printf("_ ");
        }
    }
    printf("\n");
}

bool check_word_guessed(char word[], bool guessed[]) {
    for(int i = 0; word[i] != '\0'; i++) {
        if(!guessed[i]) return false;
    }
    return true;
}

int get_user_guess(char guessed_letters[], int *attempts) {
    char guess;
    bool valid_guess = false;

    while(!valid_guess) {
        printf("Enter a letter to guess: ");
        scanf(" %c", &guess);
        
        // Check if the letter was already guessed
        valid_guess = true;
        for(int i = 0; i < *attempts; i++) {
            if(guessed_letters[i] == guess) {
                printf("You've already guessed '%c'. Try again.\n", guess);
                valid_guess = false;
                break;
            }
        }

        // If valid, add to guessed letters
        if(valid_guess) {
            guessed_letters[*attempts] = guess;
            (*attempts)++;
        }
    }

    return guess;
}

void update_guessed_status(char word[], bool guessed[], char guess) {
    for(int i = 0; word[i] != '\0'; i++) {
        if(word[i] == guess) {
            guessed[i] = true;
        }
    }
}

void play_game() {
    char words[MAX_WORDS][MAX_WORD_LENGTH];
    int word_count = 0;
    load_words(words, &word_count);

    // Randomly select a word
    srand(time(NULL));
    int random_index = rand() % word_count;
    char *selected_word = words[random_index];
    
    bool guessed[strlen(selected_word)];
    for(int i = 0; i < strlen(selected_word); i++) guessed[i] = false;

    char guessed_letters[MAX_GUESSES];
    int attempts = 0;

    printf("Welcome to Word Guessing Game!\n");
    printf("You have %d attempts to guess the word.\n", MAX_GUESSES);
    printf("The word has %lu letters.\n", strlen(selected_word));

    while(attempts < MAX_GUESSES) {
        display_word(selected_word, guessed);
        char guess = get_user_guess(guessed_letters, &attempts);
        
        // Update guessed status
        update_guessed_status(selected_word, guessed, guess);
        
        if(check_word_guessed(selected_word, guessed)) {
            printf("Congratulations! You've guessed the word: %s\n", selected_word);
            return;
        }

        // Check if the guess was wrong
        if(strchr(selected_word, guess) == NULL) {
            printf("Wrong guess!\n");
        } else {
            printf("Good guess!\n");
        }
    }

    printf("Out of attempts! The correct word was: %s\n", selected_word);
}

int main() {
    char choice;

    do {
        play_game();
        
        printf("Do you want to play again? (y/n): ");
        scanf(" %c", &choice);
    } while(choice == 'y' || choice == 'Y');

    printf("Thank you for playing!\n");

    return 0;
}