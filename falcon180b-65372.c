//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_FORTUNES 100
#define MAX_LENGTH 80

typedef struct {
    char text[MAX_LENGTH];
    int id;
} Fortune;

Fortune fortunes[MAX_FORTUNES] = {
    {"You will meet a tall dark stranger. ", 1},
    {"A great opportunity is coming your way. ", 2},
    {"Beware of false friends. ", 3},
    {"You will receive unexpected news. ", 4},
    {"A journey awaits you. ", 5},
    {"Your hard work will pay off. ", 6},
    {"Love is in the air. ", 7},
    {"Don't count your chickens before they hatch. ", 8},
    {"A friend in need is a friend indeed. ", 9},
    {"You will have good luck. ", 10}
};

void shuffle(Fortune *fortunes, int n) {
    for (int i = 0; i < n; i++) {
        int j = rand() % n;
        Fortune temp = fortunes[i];
        fortunes[i] = fortunes[j];
        fortunes[j] = temp;
    }
}

int main() {
    srand(time(NULL));
    shuffle(fortunes, MAX_FORTUNES);

    char input[MAX_LENGTH];
    printf("Welcome to the Automated Fortune Teller!\n");
    printf("What is your name? ");
    scanf("%s", input);

    int id = 0;
    for (int i = 0; i < MAX_FORTUNES; i++) {
        if (strcmp(input, fortunes[i].text) == 0) {
            id = fortunes[i].id;
            break;
        }
    }

    if (id == 0) {
        printf("I'm sorry, I don't have a fortune for you.\n");
    } else {
        printf("Your fortune is:\n");
        printf("%s\n", fortunes[id].text);
    }

    return 0;
}