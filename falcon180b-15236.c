//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FORTUNES 50

struct fortune {
    char text[80];
};

void init_fortunes(struct fortune fortunes[]) {
    int i;

    for (i = 0; i < NUM_FORTUNES; i++) {
        sprintf(fortunes[i].text, "Fortune %d", i + 1);
    }
}

int main() {
    struct fortune fortunes[NUM_FORTUNES];
    int choice;

    init_fortunes(fortunes);

    srand(time(NULL));

    while (1) {
        printf("Welcome to the Automated Fortune Teller!\n");
        printf("Please choose a fortune:\n");

        for (int i = 0; i < NUM_FORTUNES; i++) {
            printf("%d. %s\n", i + 1, fortunes[i].text);
        }

        printf("0. Exit\n");
        printf("> ");

        scanf("%d", &choice);

        if (choice == 0) {
            break;
        } else if (choice > 0 && choice <= NUM_FORTUNES) {
            printf("\nYour fortune: %s\n", fortunes[choice - 1].text);
        } else {
            printf("\nInvalid choice. Please try again.\n");
        }
    }

    return 0;
}