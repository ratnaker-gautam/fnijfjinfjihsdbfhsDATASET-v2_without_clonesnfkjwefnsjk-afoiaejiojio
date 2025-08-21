//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

enum {
    NUM_FORTUNES = 50,
    MAX_FORTUNE_LEN = 80
};

struct fortune {
    char text[MAX_FORTUNE_LEN];
    int length;
};

void generate_fortunes(struct fortune fortunes[NUM_FORTUNES]) {
    int i;

    srand(time(NULL));

    for (i = 0; i < NUM_FORTUNES; i++) {
        fortunes[i].length = rand() % (MAX_FORTUNE_LEN - 10) + 10;
        snprintf(fortunes[i].text, MAX_FORTUNE_LEN, "Your future holds %d gold coins.", rand() % 100);
    }
}

int main() {
    struct fortune fortunes[NUM_FORTUNES];
    int choice;

    generate_fortunes(fortunes);

    while (1) {
        printf("Welcome to the Automated Fortune Teller!\n");
        printf("Please choose a fortune:\n");

        for (int i = 0; i < NUM_FORTUNES; i++) {
            printf("%d) %.*s\n", i + 1, fortunes[i].length, fortunes[i].text);
        }

        printf("0) Exit\n");
        scanf("%d", &choice);

        if (choice == 0) {
            break;
        } else if (choice > 0 && choice <= NUM_FORTUNES) {
            printf("Your fortune: %.*s\n", fortunes[choice - 1].length, fortunes[choice - 1].text);
        } else {
            printf("Invalid choice.\n");
        }
    }

    return 0;
}