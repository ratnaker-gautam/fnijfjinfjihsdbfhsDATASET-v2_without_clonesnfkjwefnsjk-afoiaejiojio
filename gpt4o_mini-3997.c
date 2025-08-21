//GPT-4o-mini DATASET v1.0 Category: Typing Speed Test ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_INPUT_LENGTH 256
#define SENTENCE_LENGTH 128

void display_instructions() {
    printf("Typing Speed Test\n");
    printf("==================\n");
    printf("Type the following sentence as quickly and accurately as possible:\n\n");
}

void generate_sentence(char *sentence) {
    strcpy(sentence, "The quick brown fox jumps over the lazy dog.");
}

int calculate_wpm(int word_count, double time_taken) {
    return (int)((word_count / time_taken) * 60);
}

int word_count(const char *input) {
    int count = 0;
    const char *ptr = input;
    
    while (*ptr) {
        // Skip whitespace
        while (*ptr && (*ptr == ' ' || *ptr == '\n' || *ptr == '\t')) {
            ptr++;
        }
        
        // Count words
        if (*ptr) {
            count++;
            while (*ptr && *ptr != ' ' && *ptr != '\n' && *ptr != '\t') {
                ptr++;
            }
        }
    }
    return count;
}

void typing_speed_test() {
    char sentence[SENTENCE_LENGTH];
    char user_input[MAX_INPUT_LENGTH];
    
    display_instructions();
    generate_sentence(sentence);

    printf("\"%s\"\n\n", sentence);
    printf("Press Enter when you are ready to start typing...\n");
    getchar();

    clock_t start_time = clock();
    printf("Start typing now:\n");
    
    fgets(user_input, MAX_INPUT_LENGTH, stdin);
    clock_t end_time = clock();

    // Remove newline character from user input
    user_input[strcspn(user_input, "\n")] = 0;

    double time_taken = (double)(end_time - start_time) / CLOCKS_PER_SEC;  // Time in seconds

    int correct_word_count = 0;
    char *token = strtok(user_input, " ");
    char *sentence_token = strtok(sentence, " ");

    // Count correct words
    while (token != NULL && sentence_token != NULL) {
        if (strcmp(token, sentence_token) == 0) {
            correct_word_count++;
        }
        token = strtok(NULL, " ");
        sentence_token = strtok(NULL, " ");
    }

    int total_words = word_count(sentence);
    int correct_words = word_count(user_input);

    printf("\nTime taken: %.2f seconds\n", time_taken);
    printf("Total words in the sentence: %d\n", total_words);
    printf("Your typed words: %d\n", correct_words);
    printf("Correct words: %d\n", correct_word_count);
    printf("Typing Speed: %d WPM\n", calculate_wpm(correct_word_count, time_taken));
}

int main() {
    typing_speed_test();
    return 0;
}