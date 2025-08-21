//LLAMA2-13B DATASET v1.0 Category: Game ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LENGTH 1024

void print_rainbow(void) {
    int i, j;
    for (i = 0; i < 7; i++) {
        for (j = 0; j < 7; j++) {
            if (i == j) {
                printf("🌈");
            } else {
                printf("   ");
            }
        }
        printf("\n");
    }
}

void print_unicorn(void) {
    int i, j;
    for (i = 0; i < 7; i++) {
        for (j = 0; j < 7; j++) {
            if (i == j) {
                printf("🦄");
            } else {
                printf("   ");
            }
        }
        printf("\n");
    }
}

int main(void) {
    srand(time(NULL));

    print_rainbow();
    printf("\n");

    print_unicorn();
    printf("\n");

    for (int i = 0; i < 10; i++) {
        char str[MAX_LENGTH];
        printf("Please enter a word: ");
        fgets(str, MAX_LENGTH, stdin);
        printf("You entered: %s\n", str);
    }

    return 0;
}