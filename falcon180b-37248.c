//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FORTUNES 50
#define MAX_LENGTH 200

struct fortune {
    char text[MAX_LENGTH];
};

void generate_fortunes(struct fortune fortunes[MAX_FORTUNES]) {
    int i;

    srand(time(NULL));

    for (i = 0; i < MAX_FORTUNES; i++) {
        fortunes[i].text[0] = '\0';

        switch (rand() % 3) {
            case 0:
                strcat(fortunes[i].text, "You will have good luck today. ");
                break;
            case 1:
                strcat(fortunes[i].text, "A new opportunity will come your way. ");
                break;
            case 2:
                strcat(fortunes[i].text, "You will meet someone special today. ");
                break;
        }

        strcat(fortunes[i].text, "\n");
    }
}

void print_fortune(struct fortune fortune) {
    printf("%s", fortune.text);
}

int main() {
    struct fortune fortunes[MAX_FORTUNES];

    generate_fortunes(fortunes);

    int choice;

    do {
        printf("Enter your choice (0-%d): ", MAX_FORTUNES - 1);
        scanf("%d", &choice);

        print_fortune(fortunes[choice]);
    } while (choice >= 0 && choice < MAX_FORTUNES);

    return 0;
}