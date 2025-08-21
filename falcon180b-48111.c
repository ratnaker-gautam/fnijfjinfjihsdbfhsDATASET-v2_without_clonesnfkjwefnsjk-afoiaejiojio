//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FORTUNE_LENGTH 80
#define MAX_NUM_FORTUNES 100

typedef struct {
    char text[MAX_FORTUNE_LENGTH];
} Fortune;

Fortune fortunes[MAX_NUM_FORTUNES];
int numFortunes = 0;

void addFortune(char* text) {
    if (numFortunes >= MAX_NUM_FORTUNES) {
        printf("Error: Maximum number of fortunes reached.\n");
        return;
    }

    strcpy(fortunes[numFortunes].text, text);
    numFortunes++;
}

void generateFortune() {
    if (numFortunes == 0) {
        printf("No fortunes found.\n");
        return;
    }

    srand(time(NULL));
    int index = rand() % numFortunes;

    printf("Your fortune: %s\n", fortunes[index].text);
}

int main() {
    addFortune("You will have a great day today!");
    addFortune("Success is just around the corner.");
    addFortune("A new opportunity will present itself to you.");

    int choice;
    while (1) {
        printf("\nChoose an option:\n");
        printf("1. Add a fortune\n");
        printf("2. Generate a fortune\n");
        printf("3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1: {
                char input[MAX_FORTUNE_LENGTH];
                printf("Enter your fortune: ");
                scanf("%s", input);
                addFortune(input);
                break;
            }
            case 2: {
                generateFortune();
                break;
            }
            case 3: {
                exit(0);
            }
            default: {
                printf("Invalid option.\n");
            }
        }
    }

    return 0;
}