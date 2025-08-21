//MISTRAL-7B DATASET v1.0 Category: Typing Speed Test ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MIN_LENGTH 50
#define MAX_LENGTH 200
#define NUM_ROUNDS 5

void generate_random_string(char *str, int len) {
    int i;
    for (i = 0; i < len; i++) {
        str[i] = rand() % 26 + 'a';
    }
    str[len] = '\0';
}

void print_string(char *str) {
    int i;
    for (i = 0; i < strlen(str); i++) {
        printf("%c", str[i]);
        fflush(stdout);
        usleep(50000); // sleep for 50ms to simulate typing speed
    }
    printf("\n");
}

int main() {
    int len, rounds;
    char str[MAX_LENGTH];
    clock_t start, end;
    double elapsed_time;

    srand(time(NULL));

    printf("C TYPING SPEED TEST\n");
    printf("---------------------\n");

    for (rounds = 1; rounds <= NUM_ROUNDS; rounds++) {
        len = rand() % (MAX_LENGTH - MIN_LENGTH + 1) + MIN_LENGTH;
        generate_random_string(str, len);
        printf("Round %d: Type the following string:\n", rounds);
        print_string(str);
        printf("Your typing speed for this round is: ");

        start = clock(); // start timer
        scanf("%s", str); // read user input
        end = clock(); // stop timer
        elapsed_time = (double)(end - start) / CLOCKS_PER_SEC;
        printf(" %.2f words per minute\n", 60.0 * strlen(str) / elapsed_time);
    }

    printf("---------------------\n");
    printf("C TYPING SPEED TEST COMPLETED.\n");

    return 0;
}