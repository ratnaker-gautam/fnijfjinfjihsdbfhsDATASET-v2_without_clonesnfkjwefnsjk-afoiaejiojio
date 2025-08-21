//GPT-4o-mini DATASET v1.0 Category: Typing Speed Test ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_LINE_LENGTH 256
#define MAX_LINES 5

void display_instructions() {
    printf("Welcome to the Typing Speed Test.\n");
    printf("You will be presented with a series of lines to type.\n");
    printf("Your goal is to type each line as fast and accurately as possible.\n");
    printf("But beware, the shadows are watching! Type correctly or else...\n");
}

char** generate_lines() {
    char* lines[MAX_LINES] = {
        "The quick brown fox jumps over the lazy dog.",
        "A journey of a thousand miles begins with a single step.",
        "To be or not to be, that is the question.",
        "In the middle of difficulty lies opportunity.",
        "The only limit to our realization of tomorrow will be our doubts of today."
    };

    char** selected_lines = malloc(MAX_LINES * sizeof(char*));
    if (!selected_lines) {
        perror("Failed to allocate memory for lines");
        exit(EXIT_FAILURE);
    }
    
    for (int i = 0; i < MAX_LINES; i++) {
        selected_lines[i] = strdup(lines[i]);
        if (!selected_lines[i]) {
            perror("Failed to duplicate string");
            exit(EXIT_FAILURE);
        }
    }
    return selected_lines;
}

void free_lines(char** lines) {
    for (int i = 0; i < MAX_LINES; i++) {
        free(lines[i]);
    }
    free(lines);
}

void paranoia_mode() {
    printf("All work and no play makes Jack a dull boy...\n");
    for (int i = 0; i < 10; i++) {
        printf(".");
        fflush(stdout);
        usleep(500000);
    }
    printf("\nDid you feel that? Someone is watching...\n");
}

void run_typing_test(char** lines) {
    char input[MAX_LINE_LENGTH];
    clock_t start, end;
    int mistakes = 0;

    printf("\nPrepare your fingers... type as I say!\n");

    for (int i = 0; i < MAX_LINES; i++) {
        printf("\nLine %d: %s\n", i + 1, lines[i]);
        printf("Type: ");
        start = clock();
        fgets(input, MAX_LINE_LENGTH, stdin);
        end = clock();

        // Removing the newline character
        input[strcspn(input, "\n")] = 0;

        // Check for mistakes
        if (strcmp(input, lines[i]) != 0) {
            printf("Mistakes detected! Pay attention.\n");
            mistakes++;
        }

        double time_taken = (double)(end - start) / CLOCKS_PER_SEC;
        printf("Time taken to type: %.2f seconds\n", time_taken);
        printf("Focus! You've made %d mistakes so far...\n", mistakes);
        
        prep_for_the_worst();
    }
    
    printf("\nTest complete. You made a total of %d mistakes.\n", mistakes);
    if (mistakes > 0) {
        printf("Remember, the shadows are always watching...\n");
    }
}

void prep_for_the_worst() {
    printf("Loading...\n");
    usleep(1500000);
    printf("Are you still there?\n");
    usleep(1000000);
}

int main() {
    srand(time(NULL));
    
    display_instructions();
    paranoia_mode();

    char** test_lines = generate_lines();
    run_typing_test(test_lines);
    
    free_lines(test_lines);
    
    printf("Stay vigilant! Your typing may never be the same.\n");
    return 0;
}