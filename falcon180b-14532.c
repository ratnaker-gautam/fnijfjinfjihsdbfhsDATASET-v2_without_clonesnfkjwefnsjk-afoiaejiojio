//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_FORTUNES 100
#define MAX_FORTUNE_LENGTH 80

struct fortune {
    char text[MAX_FORTUNE_LENGTH];
    int length;
};

void generate_fortunes(struct fortune fortunes[MAX_FORTUNES]) {
    int i;
    for (i = 0; i < MAX_FORTUNES; i++) {
        fortunes[i].length = rand() % MAX_FORTUNE_LENGTH + 1;
        snprintf(fortunes[i].text, MAX_FORTUNE_LENGTH, "Your future holds %d gold coins.", rand() % 100 + 1);
    }
}

int main() {
    struct fortune fortunes[MAX_FORTUNES];
    int choice;
    char input[MAX_FORTUNE_LENGTH];

    srand(time(NULL));
    generate_fortunes(fortunes);

    while (1) {
        printf("Welcome to the Automated Fortune Teller!\n");
        printf("Please choose a fortune:\n");

        for (int i = 0; i < MAX_FORTUNES; i++) {
            printf("%d. %s\n", i + 1, fortunes[i].text);
        }

        scanf("%d", &choice);

        if (choice >= 1 && choice <= MAX_FORTUNES) {
            printf("You have chosen fortune #%d:\n%s\n", choice, fortunes[choice - 1].text);
        } else {
            printf("Invalid choice. Please try again.\n");
        }

        printf("Do you want to choose another fortune? (y/n): ");
        scanf(" %s", input);

        if (strcmp(input, "n") == 0) {
            break;
        }
    }

    return 0;
}