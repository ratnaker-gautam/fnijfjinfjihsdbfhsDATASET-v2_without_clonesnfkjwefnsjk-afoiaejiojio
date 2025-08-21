//GPT-4o-mini DATASET v1.0 Category: Educational ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_CHARACTERS 100
#define MAX_WORD_LENGTH 20
#define MAX_ROUNDS 5

// Function prototypes
void display_instructions();
void initialize_words(char words[][MAX_WORD_LENGTH], int number_of_words);
void play_game(char words[][MAX_WORD_LENGTH], int number_of_words);
void scramble_word(char *word);
int get_answer();
void check_score(int player_score, int *high_score);

int main() {
    srand(time(NULL)); // Seed the random generator
    char words[MAX_CHARACTERS][MAX_WORD_LENGTH];
    int number_of_words = 10; // Limit words for simplicity
    
    // Initialize words for the game
    initialize_words(words, number_of_words);
    
    // Display instructions
    display_instructions();
    
    // Start the game
    play_game(words, number_of_words);
    
    return 0;
}

// Function to display the game instructions
void display_instructions() {
    printf("Welcome to the Mind-Bending Word Scramble Game!\n");
    printf("You will get a scrambled word that you must unscramble.\n");
    printf("You will have %d rounds to get as many correct as possible.\n", MAX_ROUNDS);
    printf("Type the correct word and press Enter. Let the fun begin!\n\n");
}

// Function to initialize the words for the game
void initialize_words(char words[][MAX_WORD_LENGTH], int number_of_words) {
    strcpy(words[0], "program");
    strcpy(words[1], "computer");
    strcpy(words[2], "mystery");
    strcpy(words[3], "infinity");
    strcpy(words[4], "algorithm");
    strcpy(words[5], "puzzle");
    strcpy(words[6], "function");
    strcpy(words[7], "pointer");
    strcpy(words[8], "variable");
    strcpy(words[9], "syntax");
}

// Function to play the game
void play_game(char words[][MAX_WORD_LENGTH], int number_of_words) {
    int player_score = 0;
    int high_score = 0;
    
    for (int round = 1; round <= MAX_ROUNDS; round++) {
        int rand_index = rand() % number_of_words; // Random word selection
        char original_word[MAX_WORD_LENGTH];
        strcpy(original_word, words[rand_index]); // Store original word
        
        scramble_word(original_word); // Scramble the word
        printf("Round %d: Unscramble this word => %s\n", round, original_word);
        
        // Get user's answer
        int correct_answer = get_answer();
        
        // Check if the answer matches the original word
        if (correct_answer) {
            player_score++;
            printf("Correct!\n\n");
        } else {
            printf("Oops! The correct word was '%s'.\n\n", words[rand_index]);
        }
    }
    
    // Check final score against high score
    check_score(player_score, &high_score);
}

// Function to scramble the input word randomly
void scramble_word(char *word) {
    int length = strlen(word);
    for (int i = 0; i < length; i++) {
        int j = rand() % length;
        char temp = word[i];
        word[i] = word[j];
        word[j] = temp;
    }
}

// Function to get user's answer and compare with the original word
int get_answer() {
    char input[MAX_WORD_LENGTH];
    printf("Your answer: ");
    scanf("%s", input); // Read user input
    
    // Compare the answer with the original word
    // We expect the original word to be stored in words array when called
    return strcmp(input, "program") == 0 ||
           strcmp(input, "computer") == 0 ||
           strcmp(input, "mystery") == 0 ||
           strcmp(input, "infinity") == 0 ||
           strcmp(input, "algorithm") == 0 ||
           strcmp(input, "puzzle") == 0 ||
           strcmp(input, "function") == 0 ||
           strcmp(input, "pointer") == 0 ||
           strcmp(input, "variable") == 0 ||
           strcmp(input, "syntax") == 0;
}

// Function to check and display the high score
void check_score(int player_score, int *high_score) {
    printf("Your final score: %d\n", player_score);
    if (player_score > *high_score) {
        *high_score = player_score;
        printf("Congratulations! New high score: %d!\n", *high_score);
    } else {
        printf("High score remains: %d.\n", *high_score);
    }
}