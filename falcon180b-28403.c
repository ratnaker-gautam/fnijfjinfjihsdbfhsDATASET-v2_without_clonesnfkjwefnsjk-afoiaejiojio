//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define MAX_FORTUNES 100

struct fortune {
    char *text;
    int length;
};

struct fortune fortunes[MAX_FORTUNES];
int num_fortunes = 0;

void add_fortune(char *text) {
    if (num_fortunes >= MAX_FORTUNES) {
        return;
    }
    fortunes[num_fortunes].text = text;
    fortunes[num_fortunes].length = strlen(text);
    num_fortunes++;
}

int main() {
    srand(time(NULL));

    add_fortune("Your future is as uncertain as the roll of a dice.");
    add_fortune("You will meet a tall, dark stranger... or maybe a short, light one.");
    add_fortune("A great adventure awaits you, but first you must find your keys.");
    add_fortune("The answer you seek is hidden in the depths of your mind, or maybe under the couch cushions.");
    add_fortune("Beware of the cat, it knows more than it lets on.");
    add_fortune("A mysterious stranger will enter your life, bearing gifts of cheese and pickles.");
    add_fortune("You will experience a sudden urge to dance, resist it at all costs.");
    add_fortune("The path to enlightenment is paved with bubble wrap, tread lightly.");
    add_fortune("A wise man once said, 'Don't eat the yellow snow.' Heed his words.");
    add_fortune("You will discover a hidden talent for yodeling, embrace it.");

    int choice;
    char input[100];

    while (1) {
        printf("Ask the fortune teller a question or type 'quit' to exit: ");
        fgets(input, sizeof(input), stdin);
        if (strcmp(input, "quit") == 0) {
            break;
        }
        choice = rand() % num_fortunes;
        printf("%s\n", fortunes[choice].text);
    }

    return 0;
}