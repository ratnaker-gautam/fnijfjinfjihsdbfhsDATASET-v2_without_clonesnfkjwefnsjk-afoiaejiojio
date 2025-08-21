//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_FORTUNE_LENGTH 80
#define FORTUNE_FILE "fortunes.txt"

typedef struct {
    char text[MAX_FORTUNE_LENGTH];
} Fortune;

Fortune fortunes[100]; // Array to store fortunes
int num_fortunes = 0; // Number of fortunes in the array

void load_fortunes() {
    FILE *fp = fopen(FORTUNE_FILE, "r");
    if (fp == NULL) {
        printf("Error: Unable to open %s\n", FORTUNE_FILE);
        exit(1);
    }

    char line[MAX_FORTUNE_LENGTH];
    while (fgets(line, sizeof(line), fp)!= NULL) {
        strcpy(fortunes[num_fortunes].text, line);
        num_fortunes++;
    }

    fclose(fp);
}

int main() {
    srand(time(NULL));

    load_fortunes();

    printf("Welcome to the Automated Fortune Teller!\n\n");

    char choice;
    do {
        printf("Press 'c' to get a fortune cookie or 'q' to quit:\n");
        scanf(" %c", &choice);

        if (choice == 'c') {
            int index = rand() % num_fortunes;
            printf("Your fortune: %s\n", fortunes[index].text);
        }

    } while (choice!= 'q');

    return 0;
}