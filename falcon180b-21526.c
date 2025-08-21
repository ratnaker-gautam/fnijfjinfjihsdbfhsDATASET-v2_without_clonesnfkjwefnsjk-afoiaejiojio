//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FORTUNE 100

typedef struct {
    char *text;
    int length;
} Fortune;

Fortune fortunes[MAX_FORTUNE];
int num_fortunes = 0;

void add_fortune(char *text) {
    if (num_fortunes >= MAX_FORTUNE) {
        printf("Error: Too many fortunes.\n");
        return;
    }
    fortunes[num_fortunes].text = text;
    fortunes[num_fortunes].length = strlen(text);
    num_fortunes++;
}

Fortune *get_random_fortune() {
    return &fortunes[rand() % num_fortunes];
}

void tell_fortune() {
    Fortune *fortune = get_random_fortune();
    printf("%s\n", fortune->text);
}

int main() {
    add_fortune("You will have a great day!");
    add_fortune("Good luck will come your way.");
    add_fortune("You will find happiness soon.");
    add_fortune("Success is in your future.");
    add_fortune("Love is waiting for you.");
    add_fortune("You will achieve your goals.");
    add_fortune("Your dreams will come true.");
    add_fortune("You are destined for greatness.");
    add_fortune("The universe is on your side.");
    add_fortune("You will overcome any obstacle.");

    srand(time(NULL));

    while (1) {
        tell_fortune();
        printf("Press enter to get another fortune or type 'quit' to exit.\n");
        char input[100];
        fgets(input, 100, stdin);
        if (strcmp(input, "quit") == 0) {
            break;
        }
    }

    return 0;
}