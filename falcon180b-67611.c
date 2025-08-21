//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_FORTUNES 100
#define MAX_FORTUNE_LENGTH 80

typedef struct {
    char text[MAX_FORTUNE_LENGTH];
    int length;
} Fortune;

Fortune fortunes[MAX_FORTUNES];
int num_fortunes;

void add_fortune(char* text) {
    if (num_fortunes >= MAX_FORTUNES) {
        printf("Error: too many fortunes.\n");
        return;
    }

    int length = strlen(text);
    if (length > MAX_FORTUNE_LENGTH) {
        printf("Error: fortune too long.\n");
        return;
    }

    strcpy(fortunes[num_fortunes].text, text);
    fortunes[num_fortunes].length = length;
    num_fortunes++;
}

int main() {
    srand(time(NULL));

    add_fortune("You will have a great day today!");
    add_fortune("Your future is looking bright.");
    add_fortune("Good things are coming your way.");
    add_fortune("You will find success in all your endeavors.");
    add_fortune("Love is in the air for you.");
    add_fortune("You will receive unexpected news soon.");
    add_fortune("Your hard work will pay off.");
    add_fortune("You will meet someone new and exciting.");
    add_fortune("You will have a lucky break.");
    add_fortune("Your dreams will come true.");

    int choice;
    do {
        printf("Welcome to the Automated Fortune Teller!\n");
        printf("Please choose an option:\n");
        printf("1. Get a fortune\n");
        printf("2. Add a fortune\n");
        printf("3. Quit\n");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            printf("Your fortune is:\n");
            int index = rand() % num_fortunes;
            printf("%s\n", fortunes[index].text);
            break;

        case 2:
            char text[MAX_FORTUNE_LENGTH];
            printf("Enter your fortune:\n");
            scanf("%s", text);
            add_fortune(text);
            printf("Fortune added.\n");
            break;

        case 3:
            printf("Goodbye!\n");
            break;

        default:
            printf("Invalid choice.\n");
        }
    } while (choice!= 3);

    return 0;
}