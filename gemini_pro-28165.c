//GEMINI-pro DATASET v1.0 Category: Stock market tracker ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// The suspects (stocks)
#define SUSPECTS 5
char *suspect_names[] = {
    "AAPL",
    "GOOG",
    "MSFT",
    "AMZN",
    "TSLA"
};

// The case file (stock data)
typedef struct {
    char *name;
    double price;
    double change;
} Stock;

Stock case_file[SUSPECTS];

// The investigation (main function)
int main() {
    // Set the scene (initialize the case file)
    srand(time(NULL));
    for (int i = 0; i < SUSPECTS; i++) {
        Stock *stock = &case_file[i];
        stock->name = suspect_names[i];
        stock->price = 100.0 + (rand() % 100);
        stock->change = (rand() % 20) - 10;
    }

    // Examine the evidence (print the case file)
    printf("Sherlock Holmes Stock Market Tracker\n\n");
    printf("Suspect\tPrice\tChange\n");
    printf("-------\t------\t------\n");
    for (int i = 0; i < SUSPECTS; i++) {
        Stock *stock = &case_file[i];
        printf("%s\t$%.2f\t%.2f%%\n", stock->name, stock->price, stock->change);
    }

    // Identify the main suspect (stock with the largest change)
    double max_change = 0.0;
    char *main_suspect = NULL;
    for (int i = 0; i < SUSPECTS; i++) {
        Stock *stock = &case_file[i];
        if (fabs(stock->change) > max_change) {
            max_change = fabs(stock->change);
            main_suspect = stock->name;
        }
    }

    // Present the findings (print the main suspect)
    printf("\nThe main suspect is %s.\n", main_suspect);

    // Close the case (free the memory)
    for (int i = 0; i < SUSPECTS; i++) {
        free(case_file[i].name);
    }

    return 0;
}