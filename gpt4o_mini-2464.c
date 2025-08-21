//GPT-4o-mini DATASET v1.0 Category: Typing Speed Test ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <unistd.h>

#define MAX_TEXT 1024
#define MAX_INPUT 1024

void generate_text(char *text, int length) {
    const char *source = "The quick brown fox jumps over the lazy dog. "
                         "This sentence contains every letter in the English alphabet. "
                         "A journey of a thousand miles begins with a single step. "
                         "To be or not to be, that is the question. "
                         "All that glitters is not gold.";
    
    int source_length = strlen(source);
    for (int i = 0; i < length; i++) {
        text[i] = source[rand() % source_length];
    }
    text[length] = '\0';
}

int get_input(char *buffer, int max_length) {
    return read(STDIN_FILENO, buffer, max_length);
}

void calculate_speed(int c, double seconds) {
    if (seconds <= 0) {
        printf("Time duration is non-positive. Cannot calculate speed.\n");
        return;
    }
    double wpm = (c / 5.0) / (seconds / 60.0); // Average word length is 5 chars
    printf("Your typing speed is: %.2f WPM\n", wpm);
}

int main() {
    srand(time(NULL));
    char text[MAX_TEXT];
    char input[MAX_INPUT];

    printf("Welcome to the cryptic typing speed test!\n");
    printf("You will be timed while typing the following text:\n\n");

    generate_text(text, 200);
    printf("Text: %s\n\n", text);

    printf("Press Enter to start...\n");
    getchar();

    time_t start = time(NULL);
    printf("Go! Start typing:\n");

    int n = get_input(input, MAX_INPUT);
    time_t end = time(NULL);

    input[n-1] = '\0'; // Remove newline character

    double elapsed = difftime(end, start);
    printf("You typed: %s\n", input);
    
    int correct_chars = 0;
    for(int i = 0; i < n - 1; i++) { // n - 1 to exclude the null terminator
        if(input[i] == text[i]) {
            correct_chars++;
        }
    }

    printf("You typed %d characters correctly out of %lu.\n", correct_chars, strlen(text));
    calculate_speed(correct_chars, elapsed);

    printf("Thank you for participating in the typing test!\n");
    return 0;
}