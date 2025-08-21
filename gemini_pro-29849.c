//GEMINI-pro DATASET v1.0 Category: Automated Fortune Teller ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#define MAX_FORTUNES 100

typedef struct {
    char *fortune;
    int weight;
} Fortune;

Fortune fortunes[MAX_FORTUNES];

void init_fortunes() {
    fortunes[0] = (Fortune) {"You will have a great day today.", 10};
    fortunes[1] = (Fortune) {"You will meet someone special today.", 5};
    fortunes[2] = (Fortune) {"You will win a lot of money today.", 1};
    fortunes[3] = (Fortune) {"You will have a bad day today.", 5};
    fortunes[4] = (Fortune) {"You will lose a lot of money today.", 1};
    fortunes[5] = (Fortune) {"You will meet your soulmate today.", 1};
    fortunes[6] = (Fortune) {"You will have a great year this year.", 10};
    fortunes[7] = (Fortune) {"You will meet someone special this year.", 5};
    fortunes[8] = (Fortune) {"You will win a lot of money this year.", 1};
    fortunes[9] = (Fortune) {"You will have a bad year this year.", 5};
    fortunes[10] = (Fortune) {"You will lose a lot of money this year.", 1};
    fortunes[11] = (Fortune) {"You will meet your soulmate this year.", 1};
}

int get_random_fortune() {
    int total_weight = 0;
    for (int i = 0; i < MAX_FORTUNES; i++) {
        total_weight += fortunes[i].weight;
    }

    int random_number = rand() % total_weight;
    int current_weight = 0;
    for (int i = 0; i < MAX_FORTUNES; i++) {
        current_weight += fortunes[i].weight;
        if (random_number < current_weight) {
            return i;
        }
    }

    return -1;
}

int main() {
    srand(time(NULL));
    init_fortunes();
    int fortune_index = get_random_fortune();
    if (fortune_index == -1) {
        printf("No fortunes available.\n");
    } else {
        printf("%s\n", fortunes[fortune_index].fortune);
    }

    return 0;
}