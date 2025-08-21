//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>

#define MAX_FORTUNES 100

typedef struct {
    char *text;
    int probability;
} Fortune;

Fortune fortunes[MAX_FORTUNES];
int num_fortunes = 0;

void add_fortune(char *text, int probability) {
    if (num_fortunes >= MAX_FORTUNES) {
        printf("Error: Too many fortunes.\n");
        return;
    }
    fortunes[num_fortunes].text = text;
    fortunes[num_fortunes].probability = probability;
    num_fortunes++;
}

int main() {
    srand(time(NULL));

    add_fortune("Elementary, my dear Watson!", 10);
    add_fortune("The game is afoot!", 20);
    add_fortune("When you have eliminated the impossible, whatever remains, however improbable, must be the truth.", 30);
    add_fortune("It is a capital mistake to theorize before one has data.", 40);
    add_fortune("Education never ends, Watson. It is a series of lessons, with the greatest for the last.", 50);
    add_fortune("I am a brain, Watson. The rest of me is a mere appendix.", 60);
    add_fortune("I have my own methods, Watson. Let me have yours.", 70);
    add_fortune("I never guess. It is a shocking habit—destructive to the logical faculty.", 80);
    add_fortune("I am the last and highest court of appeal in detection.", 90);
    add_fortune("My name is Sherlock Holmes. It is my business to know what other people don't know.", 100);

    int total_probability = 0;
    for (int i = 0; i < num_fortunes; i++) {
        total_probability += fortunes[i].probability;
    }

    int random_number = rand() % total_probability;
    int fortune_index = 0;
    for (int i = 0; i < num_fortunes; i++) {
        if (random_number <= fortunes[i].probability) {
            fortune_index = i;
            break;
        }
        random_number -= fortunes[i].probability;
    }

    printf("Your fortune: %s\n", fortunes[fortune_index].text);

    return 0;
}