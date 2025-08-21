//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_FORTUNES 100
#define MAX_LENGTH 100

typedef struct {
    char text[MAX_LENGTH];
    int length;
} Fortune;

Fortune fortunes[MAX_FORTUNES] = {
    {"You will meet someone special today. "},
    {"A new opportunity will present itself to you. "},
    {"You will receive good news. "},
    {"Your hard work will pay off. "},
    {"You will overcome a challenge. "},
    {"You will experience a moment of clarity. "},
    {"You will have a lucky day. "},
    {"You will find what you have been searching for. "},
    {"A friend will offer you help. "},
    {"You will have a pleasant surprise. "}
};

void generateFortune() {
    int i;
    for (i = 0; i < MAX_FORTUNES; i++) {
        fortunes[i].length = strlen(fortunes[i].text);
    }
}

int main() {
    int choice;
    char input[MAX_LENGTH];

    srand(time(NULL));
    generateFortune();

    do {
        printf("Welcome to the Automated Fortune Teller!\n");
        printf("Please enter your name: ");
        scanf("%s", input);
        printf("Hello, %s! I have a fortune for you.\n", input);
        printf("Press 1 to receive your fortune or 0 to exit.\n");
        scanf("%d", &choice);

        if (choice == 1) {
            int fortuneIndex = rand() % MAX_FORTUNES;
            printf("\n%s\n", fortunes[fortuneIndex].text);
        }

    } while (choice!= 0);

    return 0;
}