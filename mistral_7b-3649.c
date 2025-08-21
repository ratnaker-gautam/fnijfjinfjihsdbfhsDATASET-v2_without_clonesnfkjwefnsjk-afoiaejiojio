//MISTRAL-7B DATASET v1.0 Category: Haunted House Simulator ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define SEED 12345
#define A 1103515245
#define C 12345
#define M 2147483647

unsigned long long int x;

void shannon_haunted_house() {
    x = SEED;

    while (1) {
        x = (A * x + C) % M;

        int scare_level = x % 10;
        int room_number = x % 5;

        printf("Scare level: %d\n", scare_level);
        printf("You are in room %d.\n", room_number);

        switch (scare_level) {
            case 0:
                printf("It's quiet here.\n");
                break;
            case 1:
                printf("You hear a faint creaking sound.\n");
                sleep(1);
                break;
            case 2:
                printf("You feel a cold draft.\n");
                sleep(2);
                break;
            case 3:
                printf("A strange shadow passes by.\n");
                sleep(3);
                break;
            case 4:
                printf("A loud bang! You jump in fear.\n");
                sleep(4);
                break;
            case 5:
                printf("A ghost appears before you!\n");
                sleep(5);
                exit(0); // Game over
        }
    }
}

int main() {
    srand(time(NULL)); // Seed with current time

    shannon_haunted_house();

    return 0;
}