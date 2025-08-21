//GPT-4o-mini DATASET v1.0 Category: Typing Speed Test ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_WORDS 100
#define MAX_LENGTH 20

// Function to clear the screen
void clear_screen() {
    printf("\033[H\033[J");
}

// Function to generate random words
void generate_words(char words[MAX_WORDS][MAX_LENGTH], int count) {
    const char *sample_words[] = {
        "survival", "apocalypse", "wasteland", "mutant", "radiation", 
        "shelter", "scavenge", "faction", "ruins", "insurgency", 
        "dystopia", "resources", "salvage", "zombie", "hope", 
        "resilience", "empire", "foreboding", "remnant", "darkness"
    };
    
    srand(time(NULL));
    
    for (int i = 0; i < count; i++) {
        strcpy(words[i], sample_words[rand() % (sizeof(sample_words) / sizeof(sample_words[0]))]);
    }
}

// Function to display words to the user
void display_words(char words[MAX_WORDS][MAX_LENGTH], int count) {
    printf("Type the following words as fast as you can:\n\n");
    for (int i = 0; i < count; i++) {
        printf("%s ", words[i]);
    }
    printf("\n\n");
}

// Function to measure typing speed
void typing_test(int word_count) {
    char input[MAX_WORDS * MAX_LENGTH];
    char words[MAX_WORDS][MAX_LENGTH];
    
    generate_words(words, word_count);
    
    clear_screen();
    display_words(words, word_count);
    
    printf("Press ENTER to start...\n");
    getchar();
    
    clear_screen();
    display_words(words, word_count);
    
    clock_t start_time = clock();
    
    // Collect the user's input
    printf("Your input: ");
    fgets(input, sizeof(input), stdin);
    
    clock_t end_time = clock();
    double time_taken = ((double)(end_time - start_time)) / CLOCKS_PER_SEC;

    // Calculate speed
    int correct_words = 0;
    char *token = strtok(input, " \n");
    for (int i = 0; token != NULL && i < word_count; i++) {
        if (strcmp(token, words[i]) == 0) {
            correct_words++;
        }
        token = strtok(NULL, " \n");
    }

    double speed = (correct_words / time_taken) * 60;  // words per minute

    // Display results
    clear_screen();
    printf("Typing Test Completed!\n");
    printf("Time taken: %.2f seconds\n", time_taken);
    printf("Correct words: %d\n", correct_words);
    printf("Typing Speed: %.2f words per minute\n", speed);
}

// Main function to execute the typing speed test
int main() {
    int word_count = 10; // Number of words to test
    printf("=== Wasteland Typing Speed Test ===\n");
    typing_test(word_count);
    printf("\nSurvive your typing test. Live on, even when it feels like the end.\n");
    return 0;
}