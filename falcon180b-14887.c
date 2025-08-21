//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FORTUNES 20
#define MAX_FORTUNE_LENGTH 100

typedef struct {
    char text[MAX_FORTUNE_LENGTH];
} Fortune;

Fortune fortunes[NUM_FORTUNES] = {
    {"You will have a lucky day today!"},
    {"You will meet someone new and exciting."},
    {"A great opportunity is coming your way."},
    {"You will receive unexpected good news."},
    {"You will find success in your endeavors."},
    {"Your hard work will pay off soon."},
    {"You will overcome any obstacles in your path."},
    {"You will experience a moment of pure joy."},
    {"You will have an unexpected adventure."},
    {"You will discover a hidden talent."},
    {"You will be blessed with good health."},
    {"You will find true love."},
    {"You will achieve financial stability."},
    {"You will have a peaceful and relaxing day."},
    {"You will have a productive and fulfilling day."},
    {"You will learn something new and valuable."},
    {"You will have a creative breakthrough."},
    {"You will receive a compliment that will brighten your day."},
    {"You will have a moment of clarity and insight."},
    {"You will have a fun and exciting day."}
};

void shuffle_fortunes(Fortune fortunes[]) {
    int i, j;
    time_t t;

    srand(time(&t));

    for (i = 0; i < NUM_FORTUNES; i++) {
        j = rand() % NUM_FORTUNES;
        Fortune temp = fortunes[i];
        fortunes[i] = fortunes[j];
        fortunes[j] = temp;
    }
}

void tell_fortune(Fortune fortunes[]) {
    int i;

    shuffle_fortunes(fortunes);

    printf("Your fortune is:\n");
    printf("%s\n", fortunes[0].text);
}

int main() {
    tell_fortune(fortunes);

    return 0;
}