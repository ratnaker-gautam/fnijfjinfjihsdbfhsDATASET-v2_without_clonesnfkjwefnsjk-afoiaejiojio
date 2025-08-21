//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: dynamic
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
        sprintf(fortunes[i].text, "Your future holds %d lucky charms.", fortunes[i].length);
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
            printf("%d. ", i + 1);
            print_fortune(fortunes[i]);
        }

        printf("0. Exit\n");
        scanf("%d", &choice);

        if (choice >= 1 && choice <= NUM_FORTUNES) {
            print_fortune(fortunes[choice - 1]);
        }

    } while (choice!= 0);

    return 0;
}