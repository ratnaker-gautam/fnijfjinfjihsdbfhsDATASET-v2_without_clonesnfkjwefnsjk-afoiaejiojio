//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FORTUNES 100
#define MAX_FORTUNE_LENGTH 80

struct fortune {
    char text[MAX_FORTUNE_LENGTH];
    int length;
};

void generate_fortunes(struct fortune fortunes[MAX_FORTUNES]) {
    int i;
    for (i = 0; i < MAX_FORTUNES; i++) {
        fortunes[i].length = rand() % (MAX_FORTUNE_LENGTH - 10) + 10;
        fortunes[i].text[0] = '\0';
        int j;
        for (j = 0; j < fortunes[i].length; j++) {
            char c = 'A' + rand() % 26;
            if (c > 'Z') {
                c = 'a' + rand() % 26;
            }
            fortunes[i].text[j] = c;
        }
        fortunes[i].text[fortunes[i].length] = '\0';
    }
}

int main() {
    srand(time(NULL));
    struct fortune fortunes[MAX_FORTUNES];
    generate_fortunes(fortunes);

    int choice;
    do {
        printf("Welcome to the Automated Fortune Teller!\n");
        printf("Please choose a fortune:\n");
        int i;
        for (i = 0; i < MAX_FORTUNES; i++) {
            printf("%d. %s\n", i + 1, fortunes[i].text);
        }
        printf("0. Exit\n");
        scanf("%d", &choice);

        if (choice >= 1 && choice <= MAX_FORTUNES) {
            printf("Your fortune: %s\n", fortunes[choice - 1].text);
        } else if (choice == 0) {
            break;
        } else {
            printf("Invalid choice.\n");
        }
    } while (1);

    return 0;
}