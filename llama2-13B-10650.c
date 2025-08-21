//LLAMA2-13B DATASET v1.0 Category: String manipulation ; Style: accurate
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_STRLEN 1024

void print_random_string(void);

int main(void)
{
    srand(time(NULL));

    print_random_string();

    return 0;
}

void print_random_string(void)
{
    char random_string[MAX_STRLEN];
    int i, j;

    for (i = 0; i < MAX_STRLEN; i++) {
        random_string[i] = 'a' + (rand() % 26);
    }

    printf("Random string: %s\n", random_string);

    for (j = 0; j < MAX_STRLEN; j++) {
        if (random_string[j] == 'a') {
            random_string[j] = 'A';
        } else if (random_string[j] == 'A') {
            random_string[j] = 'a';
        }
    }

    printf("Capitalized random string: %s\n", random_string);

    for (i = 0; i < MAX_STRLEN; i++) {
        if (random_string[i] == ' ' || random_string[i] == '\n') {
            random_string[i] = '!';
        }
    }

    printf("Punctuated random string: %s\n", random_string);

    for (j = 0; j < MAX_STRLEN; j++) {
        if (random_string[j] == 'a' || random_string[j] == 'A') {
            random_string[j] = '*';
        }
    }

    printf("Stars-and-bars random string: %s\n", random_string);

    for (i = 0; i < MAX_STRLEN; i++) {
        if (random_string[i] == 'a' || random_string[i] == 'A') {
            random_string[i] = '=';
        }
    }

    printf("Equals-and-spaces random string: %s\n", random_string);

    return 0;
}