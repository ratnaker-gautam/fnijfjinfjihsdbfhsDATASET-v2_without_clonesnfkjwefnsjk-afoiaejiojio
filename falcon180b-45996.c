//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: standalone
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

        switch (rand() % 6) {
            case 0:
                strcat(fortunes[i].text, "You will meet someone special today. ");
                break;
            case 1:
                strcat(fortunes[i].text, "A financial opportunity is coming your way. ");
                break;
            case 2:
                strcat(fortunes[i].text, "You will experience good health and vitality. ");
                break;
            case 3:
                strcat(fortunes[i].text, "A surprise awaits you in the near future. ");
                break;
            case 4:
                strcat(fortunes[i].text, "Your hard work will pay off soon. ");
                break;
            case 5:
                strcat(fortunes[i].text, "You will receive unexpected news. ");
                break;
            default:
                strcat(fortunes[i].text, "Sorry, no fortune for you. ");
        }
    }
}

void print_fortune(struct fortune fortune) {
    printf("Your fortune: %s\n", fortune.text);
}

int main() {
    struct fortune fortunes[MAX_FORTUNES];
    int choice;

    generate_fortunes(fortunes);

    do {
        printf("Enter your choice (0-%d): ", MAX_FORTUNES - 1);
        scanf("%d", &choice);

        if (choice >= 0 && choice < MAX_FORTUNES) {
            print_fortune(fortunes[choice]);
        } else {
            printf("Invalid choice.\n");
        }

        printf("Do you want to try again? (y/n): ");
        scanf(" %c", &choice);
    } while (choice == 'y' || choice == 'Y');

    return 0;
}