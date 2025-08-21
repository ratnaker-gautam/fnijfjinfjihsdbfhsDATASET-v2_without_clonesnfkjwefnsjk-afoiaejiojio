//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_FORTUNE_LENGTH 80
#define NUM_FORTUNES 100

typedef struct {
    char text[MAX_FORTUNE_LENGTH];
    int length;
} Fortune;

Fortune fortunes[NUM_FORTUNES];

void init_fortunes() {
    int i;
    FILE *f;
    char line[MAX_FORTUNE_LENGTH];

    for (i = 0; i < NUM_FORTUNES; i++) {
        sprintf(line, "fortune%d.txt", i + 1);
        if ((f = fopen(line, "r"))!= NULL) {
            if (fgets(fortunes[i].text, MAX_FORTUNE_LENGTH, f)!= NULL) {
                fortunes[i].length = strlen(fortunes[i].text);
            } else {
                fprintf(stderr, "Error reading fortune %d\n", i + 1);
                exit(1);
            }
            fclose(f);
        } else {
            fprintf(stderr, "Error opening fortune %d\n", i + 1);
            exit(1);
        }
    }
}

void tell_fortune() {
    int choice;
    char input[MAX_FORTUNE_LENGTH];

    printf("Welcome to the Automated Fortune Teller!\n\n");
    printf("Please choose a method of divination:\n");
    printf("1. Tarot cards\n2. Crystal ball\n3. Tea leaves\n");

    if (scanf("%d", &choice)!= 1 || choice < 1 || choice > 3) {
        printf("Invalid choice. Exiting.\n");
        return;
    }

    printf("Please enter a question or leave blank for a general fortune:\n");
    if (fgets(input, MAX_FORTUNE_LENGTH, stdin) == NULL) {
        strcpy(input, "");
    }

    srand(time(NULL));
    int fortune_index = rand() % NUM_FORTUNES;

    printf("\n");
    if (choice == 1) {
        printf("The tarot cards reveal:\n");
    } else if (choice == 2) {
        printf("The crystal ball shows:\n");
    } else {
        printf("The tea leaves say:\n");
    }

    printf("%s\n", fortunes[fortune_index].text);
}

int main() {
    init_fortunes();
    tell_fortune();

    return 0;
}