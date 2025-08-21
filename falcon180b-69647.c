//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FORTUNES 100

struct fortune {
    char text[80];
    int length;
};

void generate_fortunes() {
    struct fortune fortunes[NUM_FORTUNES];
    int i;

    srand(time(NULL));

    for (i = 0; i < NUM_FORTUNES; i++) {
        fortunes[i].length = rand() % 80 + 1;
        sprintf(fortunes[i].text, "Your future holds %d golden coins.", fortunes[i].length);
    }
}

void print_fortune(struct fortune fortune) {
    printf("%s\n", fortune.text);
}

int main() {
    struct fortune fortunes[NUM_FORTUNES];
    int choice;

    generate_fortunes();

    do {
        printf("Welcome to the Automated Fortune Teller!\n");
        printf("Please choose a fortune:\n");

        for (int i = 0; i < NUM_FORTUNES; i++) {
            printf("%d. %s\n", i + 1, fortunes[i].text);
        }

        printf("0. Exit\n");
        printf("> ");
        scanf("%d", &choice);

        if (choice >= 1 && choice <= NUM_FORTUNES) {
            print_fortune(fortunes[choice - 1]);
        } else if (choice == 0) {
            break;
        } else {
            printf("Invalid choice.\n");
        }

    } while (1);

    return 0;
}