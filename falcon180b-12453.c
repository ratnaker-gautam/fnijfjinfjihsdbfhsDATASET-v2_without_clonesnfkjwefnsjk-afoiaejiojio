//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FORTUNES 100
#define MAX_FORTUNE_LENGTH 80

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
                strncat(fortunes[i].text, "You will meet a tall, dark stranger. ", MAX_FORTUNE_LENGTH - strlen(fortunes[i].text));
                break;

            case 1:
                strncat(fortunes[i].text, "A great adventure awaits you. ", MAX_FORTUNE_LENGTH - strlen(fortunes[i].text));
                break;

            case 2:
                strncat(fortunes[i].text, "You will come into a large sum of money. ", MAX_FORTUNE_LENGTH - strlen(fortunes[i].text));
                break;
        }
    }
}

void print_fortune(struct fortune fortune) {
    printf("Your fortune: %s\n", fortune.text);
}

int main() {
    struct fortune fortunes[MAX_FORTUNES];

    generate_fortunes(fortunes);

    int choice;

    do {
        printf("Welcome to the Automated Fortune Teller!\n");
        printf("Please choose a fortune:\n");

        for (int i = 0; i < MAX_FORTUNES; i++) {
            printf("%d. %s\n", i + 1, fortunes[i].text);
        }

        printf("0. Exit\n");

        scanf("%d", &choice);

        if (choice > 0 && choice <= MAX_FORTUNES) {
            print_fortune(fortunes[choice - 1]);
        }

    } while (choice!= 0);

    return 0;
}