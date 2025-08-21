//MISTRAL-7B DATASET v1.0 Category: Typing Speed Test ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MIN_LENGTH 10
#define MAX_LENGTH 100
#define STRING_COUNT 10
#define TIME_PER_STRING_MS 5000

void generateRandomString(char *str, int length) {
    for (int i = 0; i < length; ++i) {
        str[i] = rand() % 26 + 'a';
    }
    str[length] = '\0';
}

int main() {
    srand(time(NULL));
    int cpm, total_chars = 0, elapsed_time = 0;
    char user_input[MAX_LENGTH + 1], str[MAX_LENGTH + 1];

    printf("Welcome to the C Typing Speed Test!\n");
    printf("==================================\n");

    for (int i = 0; i < STRING_COUNT; ++i) {
        generateRandomString(str, rand() % (MAX_LENGTH - MIN_LENGTH + 1) + MIN_LENGTH);
        printf("\nType the following string:\n'%s'\n", str);

        clock_t start = clock();
        fgets(user_input, sizeof(user_input), stdin);
        user_input[strcspn(user_input, "\n")] = '\0';

        elapsed_time += clock() - start;
        total_chars += strlen(str);

        if (strcmp(str, user_input) != 0) {
            printf("Incorrect! Try again.\n");
            i--;
            continue;
        }

        cpm = (int) (60 * (total_chars * 1000 / elapsed_time));
        printf("Correct! Your typing speed for this string is %d cpm.\n", cpm);

        printf("\n");
        memset(user_input, 0, sizeof(user_input));
        memset(str, 0, sizeof(str));
    }

    printf("\nYour overall typing speed is %d cpm.\n", cpm);

    return 0;
}