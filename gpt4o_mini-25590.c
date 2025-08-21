//GPT-4o-mini DATASET v1.0 Category: Typing Speed Test ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

#define MAX_LENGTH 256

void display_instructions() {
    printf("Welcome to the Tragic Typing Test of Romeo and Juliet!\n");
    printf("Alas, you must type the text below with great haste and accuracy:\n\n");
}

void text_for_test(char *text) {
    strcpy(text, "But, soft! What light through yonder window breaks?\n"
                  "It is the east, and Juliet is the sun.\n"
                  "Arise, fair sun, and kill the envious moon,\n"
                  "Who is already sick and pale with grief,\n"
                  "That thou her maid art far more fair than she.");
}

int calculate_wpm(int correct_chars, double seconds) {
    if (seconds == 0) return 0;
    return (correct_chars / 5) / (seconds / 60);
}

void evaluate_typed_text(const char *original, const char *typed) {
    int correct_chars = 0;
    int original_len = strlen(original);
    int typed_len = strlen(typed);

    for (int i = 0; i < original_len && i < typed_len; i++) {
        if (original[i] == typed[i]) {
            correct_chars++;
        }
    }

    printf("Your typing was evaluated:\n");
    printf("Correct Characters: %d\n", correct_chars);
    printf("Total Characters in Text: %d\n", original_len);
    printf("Errors: %d\n", original_len - correct_chars);
}

int main() {
    char text[MAX_LENGTH];
    char typed_text[MAX_LENGTH];
    clock_t start_time, end_time;
    double seconds;

    display_instructions();
    text_for_test(text);
    printf("%s\n", text);
    
    printf("\n\nNow, commence typing! Press Enter when done...\n");

    start_time = clock();
    fgets(typed_text, MAX_LENGTH, stdin);
    end_time = clock();

    seconds = ((double)(end_time - start_time)) / CLOCKS_PER_SEC;

    printf("\n\nThe spirited time taken was %.2f seconds.\n", seconds);
    int wpm = calculate_wpm(strlen(typed_text), seconds);
    printf("Your typing speed was: %d WPM.\n\n", wpm);

    evaluate_typed_text(text, typed_text);

    printf("\nThus, concludes this tragic typing test of Romeo and Juliet.\n");
    printf("May your fingers fly as freely as love's first light.\n");

    return 0;
}