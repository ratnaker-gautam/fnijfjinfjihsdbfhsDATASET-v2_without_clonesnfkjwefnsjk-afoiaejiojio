//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    char *message;
    int luck;
} Fortune;

Fortune fortunes[] = {
    {"You will have good luck today. ", 10},
    {"A pleasant surprise awaits you. ", 8},
    {"Don't count your chickens before they hatch. ", -2},
    {"You will meet someone special soon. ", 7},
    {"Your hard work will pay off. ", 9},
    {"Beware of false friends. ", -5},
    {"Success is just around the corner. ", 8},
    {"You will receive unexpected news. ", 6},
    {"A new opportunity will come your way. ", 10},
    {"Keep your eyes open for a hidden treasure. ", 7},
    {"You will have a lucky day. ", 10},
    {"A friend in need is a friend indeed. ", 9},
    {"You will find what you have been looking for. ", 8},
    {"Your dreams will come true. ", 10},
    {"A small act of kindness will go a long way. ", 7},
    {"You will be rewarded for your patience. ", 9},
    {"Don't give up, success is within reach. ", 8},
    {"Good things come to those who wait. ", 7},
    {"You will have a pleasant surprise today. ", 10},
    {"A new adventure awaits you. ", 9},
    {"You will have a lucky break. ", 8},
    {"Your hard work will be recognized. ", 10},
    {"You will have a successful day. ", 9},
    {"A new opportunity will present itself. ", 8},
    {"You will have a lucky encounter. ", 7},
    {"Your efforts will be rewarded. ", 10},
    {"A new friendship will blossom. ", 9},
    {"You will have a lucky day. ", 8},
    {"Good news is on the way. ", 7},
    {"You will have a lucky day. ", 10}
};

int main() {
    srand(time(NULL));
    int numFortunes = sizeof(fortunes) / sizeof(Fortune);
    int numFortunesToTell = 3;
    int totalLuck = 0;

    printf("Welcome to the Automated Fortune Teller!\n\n");

    for (int i = 0; i < numFortunesToTell; i++) {
        int fortuneIndex = rand() % numFortunes;
        Fortune fortune = fortunes[fortuneIndex];
        printf("%s\n", fortune.message);
        totalLuck += fortune.luck;
    }

    printf("\nYour total luck today is: %d\n", totalLuck);

    return 0;
}