//GPT-4o-mini DATASET v1.0 Category: Typing Speed Test ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_LENGTH 200
#define WORDS_COUNT 20

const char *words[WORDS_COUNT] = {
    "elephant", "horizon", "quantum", "cloud", "labyrinth", 
    "whisper", "dreamscape", "tapestry", "paradox", "celestial", 
    "nebula", "timewarp", "carnival", "illusion", "mosaic", 
    "memories", "firefly", "shadow", "silhouette", "enigma"
};

void generate_sentence(char *sentence, int length) {
    int i;
    sentence[0] = '\0';

    for (i = 0; i < length; ++i) {
        strcat(sentence, words[rand() % WORDS_COUNT]);
        if (i < length - 1) {
            strcat(sentence, " ");
        }
    }

    // Add a surreal twist
    strcat(sentence, ".");
}

double calculate_accuracy(const char *input, const char *original) {
    int correct_chars = 0;
    int i;

    for (i = 0; input[i] && original[i]; ++i) {
        if (input[i] == original[i]) {
            correct_chars++;
        }
    }

    return (double) correct_chars / strlen(original) * 100.0;
}

void display_instructions() {
    printf("Welcome to the Surrealist Typing Speed Test!\n");
    printf("You will be graced with a sentence woven from dreams.\n");
    printf("Type the sentence as swiftly as the wind sings through the trees.\n");
    printf("Upon completing the task, your typing speed will be revealed.\n");
    printf("Ready? Let the kaleidoscope of words begin...\n\n");
    sleep(2);
}

int main() {
    srand(time(0));
    char sentence[MAX_LENGTH];
    char user_input[MAX_LENGTH];
    clock_t start_time, end_time;

    display_instructions();
    
    // Generate a surreal sentence of 10 words
    generate_sentence(sentence, 10);
    
    printf("Your sentence is: '%s'\n", sentence);
    printf("Type the above sentence and press Enter when finished.\n");
    
    start_time = clock();
    fgets(user_input, MAX_LENGTH, stdin);
    end_time = clock();

    // Remove newline character from input if present
    user_input[strcspn(user_input, "\n")] = 0;

    double time_taken = (double)(end_time - start_time) / CLOCKS_PER_SEC;
    double accuracy = calculate_accuracy(user_input, sentence);

    // Calculate typing speed (words per minute)
    int words_typed = strlen(user_input) / 5; // Average word length is 5
    double wpm = (double)words_typed / (time_taken / 60);

    printf("\nYour results:\n");
    printf("Time taken: %.2f seconds\n", time_taken);
    printf("Typing Speed: %.2f words per minute\n", wpm);
    printf("Accuracy: %.2f%%\n", accuracy);

    // Surreal conclusion
    printf("\nAnd now, as the clock melts into a puddle of time,\n");
    printf("Consider the shadows of the words that danced upon your fingers.\n");
    printf("Did the walls of the labyrinth echo your thoughts?\n");
    printf("Next time, may the fireflies guide your fingertips to the stars...\n");

    return 0;
}