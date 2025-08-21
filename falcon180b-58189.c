//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    char *message;
    int length;
} Fortune;

Fortune fortunes[] = {
    {"You will meet someone special today. ", 37},
    {"A new opportunity is coming your way. ", 37},
    {"You will have good luck in the near future. ", 38},
    {"A friend will give you valuable advice. ", 37},
    {"Your hard work will pay off soon. ", 34},
    {"A pleasant surprise awaits you. ", 32},
    {"You will overcome a challenge. ", 30},
    {"You will receive a gift. ", 25},
    {"A trip is in your future. ", 27},
    {"You will have a peaceful day. ", 27}
};

int main() {
    srand(time(NULL));
    int numFortunes = sizeof(fortunes) / sizeof(Fortune);
    int randomIndex;

    printf("Welcome to the Automated Fortune Teller!\n");

    while (1) {
        printf("Press enter to receive your fortune...\n");
        getchar();

        randomIndex = rand() % numFortunes;
        printf("%s\n", fortunes[randomIndex].message);

        if (fortunes[randomIndex].length > 30) {
            printf("This is a long fortune. Press enter to continue...\n");
            getchar();
        }

        if (fortunes[randomIndex].message[fortunes[randomIndex].length - 1] == '.') {
            printf("Your fortune is:\n");
            for (int i = 0; i < fortunes[randomIndex].length - 1; i++) {
                printf("%c", fortunes[randomIndex].message[i]);
                usleep(100000);
            }
        } else {
            printf("Your fortune is:\n");
            for (int i = 0; i < fortunes[randomIndex].length; i++) {
                printf("%c", fortunes[randomIndex].message[i]);
                usleep(100000);
            }
        }

        printf("\nDo you want another fortune? (y/n): ");
        char choice;
        scanf("%c", &choice);
        if (choice == 'n') {
            break;
        }
    }

    return 0;
}