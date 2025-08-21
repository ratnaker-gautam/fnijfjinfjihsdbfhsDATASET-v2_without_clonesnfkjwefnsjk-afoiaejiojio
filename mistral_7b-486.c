//MISTRAL-7B DATASET v1.0 Category: Typing Speed Test ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define SEQ_LEN 50
#define ECHO_DELAY 100000

char sequence[SEQ_LEN];
int pos = 0;
int chars_typed = 0;
clock_t start_time, end_time;

void generate_sequence() {
    for (int i = 0; i < SEQ_LEN; ++i) {
        sequence[i] = rand() % 128 + ' '; // Generate random ASCII character
    }
    sequence[SEQ_LEN - 1] = '\0'; // Add null terminator
}

void print_sequence() {
    printf("Type the following sequence:\n");
    write(STDOUT_FILENO, sequence, SEQ_LEN);
    printf("\nReady? Press enter.\n");
    getchar();
}

void check_input(int c) {
    if (sequence[pos] != c) {
        printf("Error! You typed '%c', expected '%c'. Try again.\n", c, sequence[pos]);
        fflush(stdout);
        usleep(ECHO_DELAY);
        return;
    }

    ++chars_typed;

    if (++pos >= SEQ_LEN) {
        printf("Congratulations! You typed the sequence correctly.\n");
        start_time = clock();
        char input[SEQ_LEN];
        read(STDIN_FILENO, input, SEQ_LEN);
        end_time = clock();
        double time_taken = ((double)(end_time - start_time)) / CLOCKS_PER_SEC;
        printf("You typed '%s' in %.2fs.\n", input, time_taken);
        exit(EXIT_SUCCESS);
    }
}

int main() {
    srand(time(NULL));
    generate_sequence();
    print_sequence();

    int c;
    while ((c = getchar()) != EOF) {
        check_input(c);
    }

    printf("Error: Unexpected input.\n");
    return EXIT_FAILURE;
}