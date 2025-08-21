//MISTRAL-7B DATASET v1.0 Category: Pattern printing ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>
#include <ctype.h>

#define SENTENCE_LENGTH 38
#define NUM_FOX_JUMPS 3
#define DELAY_BETWEEN_JUMPS 100000

void print_fox_jumping(void) {
    printf("\033[1;31m"); // Set color to red
    printf("The quick ");
    usleep(rand() % 100000 + 50000);
    printf("brown fox\n");
    printf("\033[1;31m"); // Set color back to red
    printf("     ^^\n");
    printf("\033[1;31m"); // Set color to red
    printf("    |||\n");
    printf("\033[1;31m"); // Set color to red
    printf("    |__|\n");
    printf("\033[1;31m"); // Set color back to red
    printf("\n");
}

void print_lazy_dog(void) {
    printf("\033[1;33m"); // Set color to yellow
    printf("The lazy dog\n");
    printf("\033[1;33m"); // Set color back to yellow
    printf(" ___________\n");
    printf("|           |\n");
    printf("|  \\         |\n");
    printf("|   \\        |\n");
    printf("|    \\       |\n");
    printf("|     \\      |\n");
    printf("|      \\     |\n");
    printf("|       \\    |\n");
    printf("|        \\   |\n");
    printf("|__________|_\n");
    printf("\n");
}

void print_sentence(const char *sentence) {
    int len = strlen(sentence);
    int i;

    for (i = 0; i < len; i++) {
        if (isalpha(sentence[i])) {
            printf("\033[1;34m%c\033[1;34m", toupper(sentence[i])); // Set color to blue
        } else {
            printf("%c", sentence[i]);
        }
    }

    printf("\n");
}

int main(void) {
    srand(time(NULL));

    printf("\033[1;1H"); // Move cursor to home position

    while (1) {
        print_sentence("The quick brown fox jumps over the lazy dog.");
        for (int i = 0; i < NUM_FOX_JUMPS; i++) {
            print_fox_jumping();
            usleep(DELAY_BETWEEN_JUMPS);
        }
        print_lazy_dog();
        sleep(5);
    }

    return EXIT_SUCCESS;
}