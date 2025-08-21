//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FORTUNES 100
#define MAX_FORTUNE_LENGTH 80

struct fortune {
    char text[MAX_FORTUNE_LENGTH];
};

void generate_fortunes(struct fortune fortunes[]) {
    int i;

    srand(time(NULL));

    for (i = 0; i < MAX_FORTUNES; i++) {
        fortunes[i].text[0] = '\0';

        switch (rand() % 3) {
            case 0:
                strcat(fortunes[i].text, "You will meet someone new today. ");
                break;
            case 1:
                strcat(fortunes[i].text, "Good luck will come your way. ");
                break;
            case 2:
                strcat(fortunes[i].text, "A surprise awaits you. ");
                break;
            default:
                break;
        }
    }
}

void print_fortune(struct fortune fortune) {
    printf("%s\n", fortune.text);
}

int main() {
    struct fortune fortunes[MAX_FORTUNES];

    generate_fortunes(fortunes);

    int choice;

    do {
        printf("Enter your choice (1-%d): ", MAX_FORTUNES - 1);
        scanf("%d", &choice);

        if (choice >= 1 && choice <= MAX_FORTUNES - 1) {
            print_fortune(fortunes[choice - 1]);
        } else {
            printf("Invalid choice.\n");
        }

        printf("Press enter to continue...\n");
        getchar();
    } while (1);

    return 0;
}