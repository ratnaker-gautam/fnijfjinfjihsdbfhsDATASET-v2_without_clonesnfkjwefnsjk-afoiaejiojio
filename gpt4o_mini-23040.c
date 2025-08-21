//GPT-4o-mini DATASET v1.0 Category: Typing Speed Test ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>
#include <unistd.h>

#define MAX_SENTENCES 10
#define MAX_LENGTH 256

void display_intro() {
    printf("\n");
    printf("**************************************\n");
    printf("*   WELCOME TO THE TYPING SPEED TEST!  *\n");
    printf("**************************************\n");
    printf("Type the following sentences as fast as you can!\n");
    printf("Don't worry! We won't judge your typos...\n");
    printf("Ready? Set? GO!\n\n");
    sleep(2);
}

void generate_sentences(char sentences[MAX_SENTENCES][MAX_LENGTH]) {
    strcpy(sentences[0], "The quick brown fox jumps over the lazy dog.");
    strcpy(sentences[1], "A journey of a thousand miles begins with a single step.");
    strcpy(sentences[2], "Fluctuating stock prices are a reality of finance.");
    strcpy(sentences[3], "Programming is like love; it’s a journey, not a destination.");
    strcpy(sentences[4], "To be or not to be, that is the question.");
    strcpy(sentences[5], "Life is really simple, but we insist on making it complicated.");
    strcpy(sentences[6], "In the end, we will remember not the words of our enemies, but the silence of our friends.");
    strcpy(sentences[7], "The greatest glory in living lies not in never falling, but in rising every time we fall.");
    strcpy(sentences[8], "Success is not final, failure is not fatal: It is the courage to continue that counts.");
    strcpy(sentences[9], "What lies behind us and what lies before us are tiny matters compared to what lies within us.");
}

int main() {
    char sentences[MAX_SENTENCES][MAX_LENGTH];
    char user_input[MAX_LENGTH];
    double elapsed_time;
    int sentence_index;
    struct timespec start, end;

    // Generate sentences
    generate_sentences(sentences);
    
    // Display intro
    display_intro();

    // Loop over sentences
    for (sentence_index = 0; sentence_index < MAX_SENTENCES; sentence_index++) {
        printf("Type this sentence: \n\"%s\"\n", sentences[sentence_index]);
        
        // Start timer
        clock_gettime(CLOCK_MONOTONIC, &start);
        
        // Get user input
        printf("Your input: ");
        fgets(user_input, MAX_LENGTH, stdin);
        
        // Stop timer
        clock_gettime(CLOCK_MONOTONIC, &end);
        
        // Calculate time taken
        elapsed_time = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9;

        // Remove trailing newline from user input
        user_input[strcspn(user_input, "\n")] = 0;

        // Check the input
        if (strcmp(user_input, sentences[sentence_index]) == 0) {
            printf("Wow! You typed it correctly in %.2f seconds!\n", elapsed_time);
        } else {
            printf("Oops! The input doesn't match! Try again next time!\n");
            printf("Expected: \"%s\"\n", sentences[sentence_index]);
            printf("You typed: \"%s\"\n", user_input);
        }
        printf("\n");
    }

    printf("Thanks for participating in the Typing Speed Test!\n");
    printf("Keep practicing and you'll type like the wind!\n");
    printf("**************************************\n");

    return 0;
}