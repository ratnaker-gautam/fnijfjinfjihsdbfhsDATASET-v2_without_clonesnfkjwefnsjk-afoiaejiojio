//LLAMA2-13B DATASET v1.0 Category: Pattern printing ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_LENGTH 1024
#define MIN_VALUE -100
#define MAX_VALUE 100

void print_relaxed(void);
void print_numbers(int min, int max);
void print_strings(char *str1, char *str2);

int main(void)
{
    srand(time(NULL));

    print_relaxed();

    print_numbers(MIN_VALUE, MAX_VALUE);

    print_strings("Hello, World!", "This is a test");

    return 0;
}

void print_relaxed(void)
{
    printf("Relax, my friend...\n");
    sleep(rand() % 2 + 1);
    printf("It's all good...\n");
}

void print_numbers(int min, int max)
{
    for (int i = min; i <= max; i++) {
        printf("%d ", i);
        if (i % 10 == 0) {
            printf("\n");
        }
    }
    printf("\n");
}

void print_strings(char *str1, char *str2)
{
    printf("String 1: %s\n", str1);
    printf("String 2: %s\n", str2);
}