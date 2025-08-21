//GPT-4o-mini DATASET v1.0 Category: Typing Speed Test ; Style: energetic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define MAX_WORDS 50
#define MAX_WORD_LENGTH 20
#define TIME_LIMIT 30

const char *words[MAX_WORDS] = {
    "adventure", "brilliant", "courage", "dazzle", "euphoria",
    "fantastic", "galaxy", "harmony", "illumination", "jubilant",
    "kaleidoscope", "luminary", "mystique", "nectar", "opulent",
    "quest", "radiant", "symphony", "triumph", "universe",
    "vibrant", "wonderful", "xenophobia", "yonder", "zephyr",
    "alive", "bold", "curious", "delightful", "energetic",
    "fabulous", "generous", "hopeful", "inventive", "joyful",
    "kind", "lively", "magical", "nurture", "open",
    "passionate", "quirky", "restless", "sparkle", "thoughtful",
    "unforgettable", "vivacious", "whimsical", "xenial", "zeal"
};

void display_instructions() {
    printf("Welcome to the Typing Speed Test!\n");
    printf("You will have only %d seconds to type the following words.\n", TIME_LIMIT);
    printf("Type them as fast as you can and hit Enter when you're done!\n");
    printf("Let's see how fast you really are!\n\n");
    printf("Get Ready...\n");
    sleep(2);
}

void select_random_words(char random_words[][MAX_WORD_LENGTH]) {
    srand(time(NULL));
    for (int i = 0; i < MAX_WORDS; ++i) {
        int rand_index = rand() % MAX_WORDS;
        strcpy(random_words[i], words[rand_index]);
    }
}

void display_words(char random_words[][MAX_WORD_LENGTH]) {
    printf("Here are your words:\n");
    for (int i = 0; i < MAX_WORDS; ++i) {
        printf("%s ", random_words[i]);
    }
    printf("\n\n");
}

int get_user_input(char *user_input) {
    printf("Type the words and press Enter:\n");
    
    time_t start_time = time(NULL);
    fgets(user_input, MAX_WORDS * MAX_WORD_LENGTH, stdin);
    
    time_t end_time = time(NULL);
    double elapsed_time = difftime(end_time, start_time);
    
    return elapsed_time;
}

void calculate_accuracy(char *user_input, char random_words[][MAX_WORD_LENGTH], int elapsed_time) {
    int correct_count = 0;
    
    // Split the user input into words
    char *token = strtok(user_input, " \n");
    while (token != NULL) {
        for (int i = 0; i < MAX_WORDS; ++i) {
            if (strcmp(token, random_words[i]) == 0) {
                correct_count++;
                break;
            }
        }
        token = strtok(NULL, " \n");
    }
    
    float accuracy = ((float)correct_count / MAX_WORDS) * 100;
    printf("\nTime taken: %.2f seconds\n", elapsed_time);
    printf("You typed %d out of %d words correctly!\n", correct_count, MAX_WORDS);
    printf("Your accuracy: %.2f%%\n", accuracy);
}

int main() {
    display_instructions();
    
    char random_words[MAX_WORDS][MAX_WORD_LENGTH];
    select_random_words(random_words);
    display_words(random_words);

    char user_input[MAX_WORDS * MAX_WORD_LENGTH];
    int elapsed_time = get_user_input(user_input);

    if (elapsed_time > TIME_LIMIT) {
        printf("Time's up! You took too long!\n");
    } else {
        calculate_accuracy(user_input, random_words, elapsed_time);
    }

    return 0;
}