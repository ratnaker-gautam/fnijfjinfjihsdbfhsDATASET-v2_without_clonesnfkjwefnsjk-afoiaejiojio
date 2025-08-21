//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to generate a random number between 1 and n
int rand_num(int n)
{
    return rand() % n + 1;
}

// Function to print the fortunes
void print_fortunes(char *fortunes[], int num_fortunes)
{
    int i;
    for (i = 0; i < num_fortunes; i++) {
        printf("%s\n", fortunes[i]);
    }
}

// Function to choose a random fortune
char *choose_fortune(char *fortunes[], int num_fortunes)
{
    int i = rand_num(num_fortunes);
    return fortunes[i - 1];
}

// Main function
int main()
{
    // Initialize the fortunes array
    char *fortunes[] = {
        "You will have a happy and prosperous life.",
        "You will find true love and happiness.",
        "You will be successful in your career.",
        "You will travel the world and see amazing things.",
        "You will have good health and a long life.",
        "You will have many friends and be well-liked.",
        "You will overcome any challenges that come your way.",
        "You will be blessed with a large and loving family.",
        "You will achieve your dreams and goals.",
        "You will be wise and make good decisions in life."
    };

    // Initialize the number of fortunes
    int num_fortunes = sizeof(fortunes) / sizeof(fortunes[0]);

    // Print the fortunes
    print_fortunes(fortunes, num_fortunes);

    // Choose a random fortune
    char *fortune = choose_fortune(fortunes, num_fortunes);

    // Print the chosen fortune
    printf("Your fortune is: %s\n", fortune);

    return 0;
}