//GEMINI-pro DATASET v1.0 Category: Automated Fortune Teller ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define FORTUNE_COUNT 10

typedef struct {
    char *fortune;
    int weight;
} Fortune;

Fortune fortunes[] = {
    {"You will have a long and happy life.", 10},
    {"You will be rich and famous.", 10},
    {"You will find true love.", 10},
    {"You will travel the world.", 10},
    {"You will make a difference in the world.", 10},
    {"You will be successful in everything you do.", 10},
    {"You will have a happy and fulfilling life.", 10},
    {"You will be loved and cherished by all.", 10},
    {"You will have a long and prosperous life.", 10},
    {"You will be a great success in life.", 10},
};

int get_random_fortune() {
    int total_weight = 0;
    for (int i = 0; i < FORTUNE_COUNT; i++) {
        total_weight += fortunes[i].weight;
    }

    int random_weight = rand() % total_weight;

    int current_weight = 0;
    for (int i = 0; i < FORTUNE_COUNT; i++) {
        current_weight += fortunes[i].weight;
        if (current_weight >= random_weight) {
            return i;
        }
    }

    return -1;
}

void print_fortune(int fortune_index) {
    printf("%s\n", fortunes[fortune_index].fortune);
}

int main() {
    srand(time(NULL));

    int fortune_index = get_random_fortune();
    print_fortune(fortune_index);

    return 0;
}