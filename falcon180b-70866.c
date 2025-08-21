//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORDS 100
#define WORD_LENGTH 5

char words[MAX_WORDS][WORD_LENGTH];
int word_count = 0;

// Function to generate random words
void generate_words() {
    srand(time(NULL));
    for (int i = 0; i < MAX_WORDS; i++) {
        int rand_index = rand() % 26;
        words[i][0] = 'a' + rand_index;
        for (int j = 1; j < WORD_LENGTH; j++) {
            rand_index = rand() % 26;
            words[i][j] = 'a' + rand_index;
        }
    }
}

// Function to print the words for the user to type
void print_words() {
    printf("Enter the following words:\n");
    for (int i = 0; i < word_count; i++) {
        printf("%s ", words[i]);
    }
    printf("\n");
}

// Function to check if the user's input matches the words
int check_input(char input[WORD_LENGTH]) {
    for (int i = 0; i < word_count; i++) {
        int match_count = 0;
        for (int j = 0; j < WORD_LENGTH; j++) {
            if (input[j] == words[i][j]) {
                match_count++;
            }
        }
        if (match_count == WORD_LENGTH) {
            return 1;
        }
    }
    return 0;
}

// Function to calculate the user's typing speed
float calculate_speed(int correct_words, int time_taken) {
    float speed = (float)correct_words / (float)time_taken;
    return speed;
}

int main() {
    int correct_words = 0;
    int time_taken = 0;
    int i, j;

    // Generate random words
    generate_words();

    // Get the number of words from the user
    printf("How many words do you want to type? ");
    scanf("%d", &word_count);

    // Print the words for the user to type
    print_words();

    // Get the user's input
    char input[WORD_LENGTH];
    for (i = 0; i < word_count; i++) {
        scanf("%s", input);

        // Check if the input matches the words
        if (check_input(input)) {
            correct_words++;
        }
    }

    // Calculate the time taken by the user
    clock_t start_time = clock();
    for (i = 0; i < word_count; i++) {
        scanf("%s", input);

        // Check if the input matches the words
        if (check_input(input)) {
            correct_words++;
        }
    }
    time_taken = ((float)clock() - start_time) / CLOCKS_PER_SEC;

    // Calculate the user's typing speed
    float speed = calculate_speed(correct_words, time_taken);

    // Print the results
    printf("You typed %d out of %d words correctly.\n", correct_words, word_count);
    printf("Your typing speed is %.2f words per second.\n", speed);

    return 0;
}