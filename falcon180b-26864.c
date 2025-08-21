//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: Dennis Ritchie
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
                strcat(fortunes[i].text, "You will find happiness in unexpected places.");
                break;
            case 1:
                strcat(fortunes[i].text, "A new opportunity is waiting for you around the corner.");
                break;
            case 2:
                strcat(fortunes[i].text, "Your hard work will pay off soon.");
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
        printf("Press 1 to get a new fortune or 0 to exit.\n");
        scanf("%d", &choice);

        if (choice == 1) {
            int index;

            do {
                index = rand() % MAX_FORTUNES;
            } while (fortunes[index].text[0] == '\0');

            print_fortune(fortunes[index]);
        }
    } while (choice!= 0);

    return 0;
}