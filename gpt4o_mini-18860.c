//GPT-4o-mini DATASET v1.0 Category: Typing Speed Test ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_WORDS 100
#define MAX_LENGTH 20
#define TIMER_DURATION 60

// Function to generate random words
void generate_words(char words[MAX_WORDS][MAX_LENGTH], int count) {
    const char *sample_words[] = {
        "apple", "banana", "orange", "grape", "pear", "kiwi", 
        "peach", "melon", "berry", "plum", "fig", "lemon", 
        "lime", "cherry", "apricot", "date", "mango", "papaya"
    };
    int sample_size = sizeof(sample_words) / sizeof(sample_words[0]);

    for (int i = 0; i < count; i++) {
        strcpy(words[i], sample_words[rand() % sample_size]);
    }
}

// Function to display the words
void display_words(char words[MAX_WORDS][MAX_LENGTH], int count) {
    printf("Type the following words:\n");
    for (int i = 0; i < count; i++) {
        printf("%s ", words[i]);
    }
    printf("\n");
}

// Function to get user input
void get_user_input(char *input, int max_length) {
    fgets(input, max_length, stdin);
    input[strcspn(input, "\n")] = 0;  // Remove newline character
}

// Function to calculate the typing speed
float calculate_speed(int word_count, float time_taken) {
    return (word_count / time_taken) * 60;  // Words per minute
}

// Main typing test function
void typing_speed_test() {
    char words[MAX_WORDS][MAX_LENGTH];
    char user_input[MAX_WORDS * MAX_LENGTH];
    int word_count = 10;
    float time_taken;
    
    generate_words(words, word_count);
    display_words(words, word_count);

    printf("You have %d seconds to type the above words. Ready? Press Enter to start...\n", TIMER_DURATION);
    getchar();  // Wait for user to press Enter

    time_t start_time = time(NULL);
    printf("Start typing:\n");
    
    get_user_input(user_input, sizeof(user_input));

    time_taken = difftime(time(NULL), start_time);

    // Count the number of correctly typed words
    int correct_words = 0;
    char *token = strtok(user_input, " ");
    while (token != NULL) {
        for (int i = 0; i < word_count; i++) {
            if (strcmp(token, words[i]) == 0) {
                correct_words++;
                break;
            }
        }
        token = strtok(NULL, " ");
    }

    float speed = calculate_speed(correct_words, time_taken);
    printf("You typed %d out of %d words correctly.\n", correct_words, word_count);
    printf("Your typing speed is: %.2f words per minute.\n", speed);
}

// Main function
int main() {
    srand(time(NULL)); // Seed the random number generator
    typing_speed_test();
    return 0;
}