//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

typedef struct {
    char message[100];
    int length;
    int index;
} Fortune;

Fortune fortunes[] = {
    {"You will meet someone special today. ", 39, 0},
    {"A new opportunity is coming your way. ", 40, 0},
    {"You will receive good news soon. ", 33, 0},
    {"Your hard work will pay off. ", 38, 0},
    {"You will overcome a challenge. ", 41, 0},
    {"A friend will help you in need. ", 39, 0},
    {"You will find success in your career. ", 44, 0},
    {"You will experience a moment of joy. ", 37, 0},
    {"You will travel to a new place. ", 41, 0},
    {"You will learn something new. ", 35, 0}
};

void shuffle(Fortune* fortunes, int size) {
    for (int i = 0; i < size; i++) {
        int j = rand() % size;
        Fortune temp = fortunes[i];
        fortunes[i] = fortunes[j];
        fortunes[j] = temp;
    }
}

void print_fortune(Fortune fortune) {
    for (int i = 0; i < fortune.length; i++) {
        printf("%c", fortune.message[i]);
        usleep(100000); // delay for dramatic effect
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    shuffle(fortunes, sizeof(fortunes) / sizeof(Fortune));

    int choice;
    printf("Welcome to the Automated Fortune Teller!\n");
    printf("Please choose a number between 1 and 10:\n");
    for (int i = 0; i < sizeof(fortunes) / sizeof(Fortune); i++) {
        printf("%d. %s\n", i + 1, fortunes[i].message);
    }
    scanf("%d", &choice);

    print_fortune(fortunes[choice - 1]);

    return 0;
}