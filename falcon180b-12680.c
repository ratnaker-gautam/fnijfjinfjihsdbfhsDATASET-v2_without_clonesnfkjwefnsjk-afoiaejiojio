//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FORTUNES 100
#define MAX_LENGTH 80

struct fortune {
    char text[MAX_LENGTH];
};

void generate_fortunes(struct fortune fortunes[]) {
    int i;
    srand(time(NULL));
    for (i = 0; i < MAX_FORTUNES; i++) {
        switch (rand() % 4) {
            case 0:
                strcpy(fortunes[i].text, "You will have a great day today!");
                break;
            case 1:
                strcpy(fortunes[i].text, "Good luck will come your way soon!");
                break;
            case 2:
                strcpy(fortunes[i].text, "You will meet someone special today!");
                break;
            case 3:
                strcpy(fortunes[i].text, "A pleasant surprise is waiting for you!");
                break;
            default:
                strcpy(fortunes[i].text, "Unknown fortune");
                break;
        }
    }
}

void print_fortune(struct fortune fortune) {
    printf("%s\n", fortune.text);
}

int main() {
    struct fortune fortunes[MAX_FORTUNES];
    int choice, num_fortunes;

    generate_fortunes(fortunes);

    printf("Welcome to the Automated Fortune Teller!\n");
    printf("How many fortunes would you like to hear? ");
    scanf("%d", &num_fortunes);

    if (num_fortunes > MAX_FORTUNES || num_fortunes <= 0) {
        printf("Invalid number of fortunes. Hearing one fortune.\n");
        num_fortunes = 1;
    }

    int fortunes_heard = 0;
    while (fortunes_heard < num_fortunes && fortunes_heard < MAX_FORTUNES) {
        printf("Press 1 to hear a fortune or 0 to quit: ");
        scanf("%d", &choice);

        if (choice == 1) {
            print_fortune(fortunes[fortunes_heard]);
            fortunes_heard++;
        } else {
            printf("Thank you for using the Automated Fortune Teller!\n");
            break;
        }
    }

    return 0;
}