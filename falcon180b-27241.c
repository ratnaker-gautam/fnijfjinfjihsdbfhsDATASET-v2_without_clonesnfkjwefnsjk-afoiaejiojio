//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FORTUNES 20

struct fortune {
    char *text;
};

void generate_fortunes() {
    struct fortune fortunes[NUM_FORTUNES] = {
        {"You will have a prosperous day."},
        {"You will meet someone special today."},
        {"A new opportunity will come your way."},
        {"You will receive good news."},
        {"You will have a successful trip."},
        {"You will be blessed with good health."},
        {"You will find what you are looking for."},
        {"You will overcome a challenge."},
        {"You will have a peaceful day."},
        {"You will have a creative idea."},
        {"You will have a happy surprise."},
        {"You will have a productive day."},
        {"You will have a lucky day."},
        {"You will have a joyful day."},
        {"You will have a delightful day."},
        {"You will have a pleasant day."},
        {"You will have a memorable day."},
        {"You will have a fun day."},
        {"You will have a fantastic day."},
        {"You will have a wonderful day."}
    };
}

void shuffle_fortunes(struct fortune fortunes[NUM_FORTUNES]) {
    int i, j;
    srand(time(NULL));
    for (i = 0; i < NUM_FORTUNES; i++) {
        j = rand() % NUM_FORTUNES;
        struct fortune temp = fortunes[i];
        fortunes[i] = fortunes[j];
        fortunes[j] = temp;
    }
}

void print_fortune(struct fortune fortune) {
    printf("Your fortune: %s\n", fortune.text);
}

int main() {
    struct fortune fortunes[NUM_FORTUNES];
    generate_fortunes();
    shuffle_fortunes(fortunes);
    print_fortune(fortunes[0]);
    return 0;
}