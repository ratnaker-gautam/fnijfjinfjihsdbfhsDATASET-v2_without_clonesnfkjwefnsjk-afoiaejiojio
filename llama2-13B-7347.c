//LLAMA2-13B DATASET v1.0 Category: Pattern printing ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_STRING_LENGTH 1024
#define MAX_NUMBER_OF_STARS 10

void print_star(int num_stars);
void print_pattern(char *pattern, int num_stars);

int main() {
    char pattern[MAX_STRING_LENGTH];
    int num_stars = 5;

    // Generate a random pattern
    for (int i = 0; i < MAX_STRING_LENGTH; i++) {
        pattern[i] = '*';
    }
    srand(time(NULL));
    for (int i = 0; i < MAX_NUMBER_OF_STARS; i++) {
        int random_index = rand() % MAX_STRING_LENGTH;
        pattern[random_index] = ' ';
    }

    // Print the pattern
    print_pattern(pattern, num_stars);

    return 0;
}

void print_star(int num_stars) {
    for (int i = 0; i < num_stars; i++) {
        printf("*");
    }
    printf("\n");
}

void print_pattern(char *pattern, int num_stars) {
    int i = 0;
    while (pattern[i] != '\0') {
        if (pattern[i] == '*') {
            print_star(num_stars);
        } else {
            printf("%c", pattern[i]);
        }
        i++;
    }
}