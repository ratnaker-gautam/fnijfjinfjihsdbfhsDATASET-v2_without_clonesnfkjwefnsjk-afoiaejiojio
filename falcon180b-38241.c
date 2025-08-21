//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FORTUNES 100
#define MAX_FORTUNE_LENGTH 100

struct fortune {
    char text[MAX_FORTUNE_LENGTH];
};

void generate_fortunes(struct fortune fortunes[MAX_FORTUNES]) {
    int i;

    srand(time(NULL));

    for (i = 0; i < MAX_FORTUNES; i++) {
        fortunes[i].text[0] = '\0';

        switch (rand() % 3) {
            case 0:
                strcat(fortunes[i].text, "You will have a great day today!");
                break;
            case 1:
                strcat(fortunes[i].text, "Success is within your reach!");
                break;
            case 2:
                strcat(fortunes[i].text, "A new opportunity is coming your way!");
                break;
        }
    }
}

void print_fortune(struct fortune fortune) {
    printf("Your fortune is:\n%s\n", fortune.text);
}

int main() {
    struct fortune fortunes[MAX_FORTUNES];

    generate_fortunes(fortunes);

    int choice;

    do {
        printf("Welcome to the Automated Fortune Teller!\n");
        printf("Please choose a number between 1 and %d:\n", MAX_FORTUNES);

        scanf("%d", &choice);

        if (choice >= 1 && choice <= MAX_FORTUNES) {
            print_fortune(fortunes[choice - 1]);
        } else {
            printf("Invalid choice!\n");
        }

        printf("Do you want to try again? (y/n): ");
        scanf(" %c", &choice);

    } while (choice == 'y' || choice == 'Y');

    return 0;
}