//Falcon-180B DATASET v1.0 Category: Procedural Space Adventure ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(0));
    int choice;
    int health = 100;
    int score = 0;

    printf("Welcome to the Space Adventure!\n");
    printf("You are a brave astronaut exploring the galaxy.\n");
    printf("Your mission is to collect as many artifacts as possible.\n");
    printf("Be careful, there are many dangers in space!\n");

    int artifact_count = rand() % 5 + 1; // Generate a random number of artifacts between 1 and 5
    int artifacts_collected = 0;

    while (artifacts_collected < artifact_count) {
        int event = rand() % 6; // Generate a random event

        switch (event) {
            case 0:
                printf("You find an ancient artifact! ");
                score += 10;
                artifacts_collected++;
                break;
            case 1:
                printf("You encounter a hostile alien race! ");
                health -= 20;
                break;
            case 2:
                printf("You discover a beautiful nebula! ");
                score += 5;
                break;
            case 3:
                printf("You narrowly avoid a meteor shower! ");
                break;
            case 4:
                printf("You stumble upon a black hole! ");
                health -= 30;
                break;
            case 5:
                printf("You discover a new planet! ");
                score += 15;
                artifacts_collected++;
                break;
        }

        printf("\nYour health is %d and your score is %d\n", health, score);

        if (health <= 0) {
            printf("Game over! You have been defeated by the dangers of space.\n");
            return 0;
        }
    }

    printf("\nCongratulations! You have collected all the artifacts and completed your mission!\n");
    printf("Your final score is %d\n", score);

    return 0;
}