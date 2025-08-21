//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FORTUNES 100

struct fortune {
    char text[80];
    int length;
};

void generate_fortunes(struct fortune fortunes[]) {
    int i;

    for (i = 0; i < MAX_FORTUNES; i++) {
        fortunes[i].length = rand() % 81;
        snprintf(fortunes[i].text, fortunes[i].length + 1, "Your future is %s",
                (rand() % 2)? "bright" : "uncertain");
    }
}

int main(void) {
    struct fortune fortunes[MAX_FORTUNES];
    int choice, i;

    srand(time(NULL));
    generate_fortunes(fortunes);

    while (1) {
        printf("Welcome to the Automated Fortune Teller!\n");
        printf("Please choose a fortune:\n");

        for (i = 0; i < MAX_FORTUNES; i++) {
            printf("%d. %s\n", i + 1, fortunes[i].text);
        }

        printf("0. Exit\n");
        printf("> ");

        if (scanf("%d", &choice)!= 1 || choice < 1 || choice > MAX_FORTUNES) {
            printf("Invalid choice.\n");
            continue;
        }

        printf("Your fortune: %s\n", fortunes[choice - 1].text);

        if (choice == 0) {
            break;
        }
    }

    return 0;
}