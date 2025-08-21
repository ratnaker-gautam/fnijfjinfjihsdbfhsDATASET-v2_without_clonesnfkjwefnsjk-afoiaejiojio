//GPT-4o-mini DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TERMS 50
#define MAX_LINE_LENGTH 100

void clear_screen() {
    printf("\033[H\033[J"); // ANSI escape code to clear screen
}

void draw_fibonacci(int terms[]) {
    for (int i = 0; i < MAX_TERMS; i++) {
        if (terms[i] == 0 && i > 1) break; // Stop if the term is zero and we're past the first two
        int space = terms[i] / 2; // Make space relative to value for a visual effect
        printf("%*s", space, " "); // Center the number with spaces
        printf("%d\n", terms[i]);
    }
}

void generate_fibonacci(int terms[], int count) {
    if (count < 1) return;

    terms[0] = 0;
    if (count > 1) terms[1] = 1;

    for (int i = 2; i < count; i++) {
        terms[i] = terms[i-1] + terms[i-2];
    }
}

void display_menu() {
    printf("Fibonacci Sequence Visualizer\n");
    printf("1. Generate Fibonacci Sequence\n");
    printf("2. Exit\n");
    printf("Choose an option (1/2): ");
}

int main() {
    int fibonacci_terms[MAX_TERMS] = {0};
    int num_terms = 0;
    char input[10];

    while (1) {
        clear_screen();
        display_menu();
        fgets(input, sizeof(input), stdin);

        if (strcmp(input, "1\n") == 0) {
            printf("\nEnter the number of terms (max 50): ");
            fgets(input, sizeof(input), stdin);
            num_terms = atoi(input);

            if (num_terms > MAX_TERMS) {
                printf("\nError: Exceeds maximum limit of %d. Try again.\n", MAX_TERMS);
                continue;
            } else if (num_terms <= 0) {
                printf("\nError: Please enter a positive integer.\n");
                continue;
            }

            generate_fibonacci(fibonacci_terms, num_terms);
            clear_screen();
            printf("Fibonacci Sequence up to %d terms:\n\n", num_terms);
            draw_fibonacci(fibonacci_terms);
            
            printf("\nPress Enter to continue...");
            fgetc(stdin); // Wait for user input to continue
            fgetc(stdin);
        } else if (strcmp(input, "2\n") == 0) {
            break; // Exit the program
        } else {
            printf("\nInvalid option. Please choose 1 or 2.\n");
            continue;
        }
    }

    return 0;
}