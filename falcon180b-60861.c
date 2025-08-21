//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>

#define MAX_FORTUNE_LENGTH 80
#define NUM_FORTUNES 100

typedef struct {
    char text[MAX_FORTUNE_LENGTH];
    int length;
} fortune;

void generate_fortunes(fortune fortunes[], int num_fortunes) {
    for (int i = 0; i < num_fortunes; i++) {
        fortunes[i].length = rand() % (MAX_FORTUNE_LENGTH - 10) + 10;
        for (int j = 0; j < fortunes[i].length; j++) {
            fortunes[i].text[j] = rand() % 26 + 'a';
        }
        fortunes[i].text[fortunes[i].length] = '\0';
    }
}

void print_fortune(fortune fortune) {
    printf("Your fortune: %s\n", fortune.text);
}

int main() {
    srand(time(NULL));

    fortune fortunes[NUM_FORTUNES];
    generate_fortunes(fortunes, NUM_FORTUNES);

    int choice;
    do {
        printf("Welcome to the Automated Fortune Teller!\n");
        printf("Please choose a fortune:\n");
        for (int i = 0; i < NUM_FORTUNES; i++) {
            printf("%d. ", i + 1);
        }
        printf("0. Exit\n");
        scanf("%d", &choice);

        if (choice >= 1 && choice <= NUM_FORTUNES) {
            print_fortune(fortunes[choice - 1]);
        }

    } while (choice!= 0);

    return 0;
}