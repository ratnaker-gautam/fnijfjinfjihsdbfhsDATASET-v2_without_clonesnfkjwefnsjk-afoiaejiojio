//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FORTUNES 100

struct fortune {
    char text[80];
    int length;
};

void generate_fortunes() {
    struct fortune fortunes[MAX_FORTUNES];
    int i, j, length;

    srand(time(NULL));

    for (i = 0; i < MAX_FORTUNES; i++) {
        fortunes[i].length = rand() % 80 + 1;
        for (j = 0; j < fortunes[i].length; j++) {
            fortunes[i].text[j] = rand() % 26 + 'A';
        }
        fortunes[i].text[fortunes[i].length - 1] = '\0';
    }
}

void print_fortune(struct fortune fortune) {
    printf("%s\n", fortune.text);
}

int main() {
    struct fortune fortunes[MAX_FORTUNES];
    int choice, i;

    generate_fortunes();

    while (1) {
        printf("Welcome to the Automated Fortune Teller!\n");
        printf("Please choose a fortune:\n");

        for (i = 0; i < MAX_FORTUNES; i++) {
            printf("%d. ", i + 1);
        }

        printf("\n> ");
        scanf("%d", &choice);

        if (choice >= 1 && choice <= MAX_FORTUNES) {
            print_fortune(fortunes[choice - 1]);
        } else {
            printf("Invalid choice.\n");
        }

        printf("\nDo you want to choose another fortune? (y/n) > ");
        scanf(" %c", &choice);

        if (choice!= 'y') {
            break;
        }
    }

    return 0;
}