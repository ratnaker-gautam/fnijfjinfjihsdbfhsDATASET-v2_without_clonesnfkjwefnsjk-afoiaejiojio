//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));
    int num_theories = rand() % 10 + 1;
    printf("Welcome to the Random Conspiracy Theory Generator!\n");
    printf("Generating %d theories...\n\n", num_theories);

    for (int i = 0; i < num_theories; i++) {
        printf("Theory #%d:\n", i + 1);
        printf("The moon landing was ");
        if (rand() % 2 == 0) {
            printf("real.\n");
        } else {
            printf("fake.\n");
        }

        printf("9/11 was ");
        if (rand() % 2 == 0) {
            printf("an inside job.\n");
        } else {
            printf("not an inside job.\n");
        }

        printf("The Illuminati ");
        if (rand() % 2 == 0) {
            printf("controls the world.\n");
        } else {
            printf("does not control the world.\n");
        }

        printf("Bigfoot is ");
        if (rand() % 2 == 0) {
            printf("real.\n");
        } else {
            printf("not real.\n");
        }

        printf("The government is hiding ");
        if (rand() % 2 == 0) {
            printf("aliens.\n");
        } else {
            printf("nothing.\n");
        }

        printf("The Earth is ");
        if (rand() % 2 == 0) {
            printf("flat.\n");
        } else {
            printf("round.\n");
        }

        printf("Elvis Presley is ");
        if (rand() % 2 == 0) {
            printf("alive.\n");
        } else {
            printf("dead.\n");
        }

        printf("The Bermuda Triangle is ");
        if (rand() % 2 == 0) {
            printf("dangerous.\n");
        } else {
            printf("safe.\n");
        }

        printf("Area 51 contains ");
        if (rand() % 2 == 0) {
            printf("aliens.\n");
        } else {
            printf("nothing interesting.\n");
        }

        printf("The Titanic sank because of ");
        if (rand() % 2 == 0) {
            printf("an iceberg.\n");
        } else {
            printf("a bomb.\n");
        }
    }

    return 0;
}