//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: happy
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

    for (i = 0; i < MAX_FORTUNES; ++i) {
        fortunes[i].text[0] = '\0';

        switch (rand() % 3) {
            case 0:
                strcat(fortunes[i].text, "You will have good luck today! ");
                break;
            case 1:
                strcat(fortunes[i].text, "A new opportunity is coming your way. ");
                break;
            case 2:
                strcat(fortunes[i].text, "Someone special is thinking of you. ");
                break;
        }
    }
}

void print_fortune(const struct fortune *fortune) {
    printf("Your fortune: %s\n", fortune->text);
}

int main() {
    struct fortune fortunes[MAX_FORTUNES];
    int choice;

    generate_fortunes(fortunes);

    do {
        printf("Welcome to the Automated Fortune Teller!\n");
        printf("Please choose a fortune:\n");

        for (int i = 0; i < MAX_FORTUNES; ++i) {
            printf("%d. %s\n", i + 1, fortunes[i].text);
        }

        printf("0. Exit\n");

        scanf("%d", &choice);

        if (choice >= 1 && choice <= MAX_FORTUNES) {
            print_fortune(&fortunes[choice - 1]);
        } else if (choice!= 0) {
            printf("Invalid choice.\n");
        }

    } while (choice!= 0);

    return 0;
}