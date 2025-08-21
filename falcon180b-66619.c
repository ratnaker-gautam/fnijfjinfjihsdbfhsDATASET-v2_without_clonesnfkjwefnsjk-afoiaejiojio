//Falcon-180B DATASET v1.0 Category: Procedural Space Adventure ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int choice;
    int credits = 0;
    int health = 100;
    time_t start_time, end_time;
    srand(time(NULL));

    printf("Welcome to the Cyberpunk Space Adventure!\n");

    while(1) {
        printf("You have %d credits and %d health points.\n", credits, health);
        printf("What would you like to do?\n");
        printf("1. Buy equipment\n");
        printf("2. Go on a mission\n");
        printf("3. Visit the doctor\n");
        printf("4. Quit\n");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                credits -= rand() % 50 + 10;
                printf("You bought some equipment for %d credits.\n", credits);
                break;
            case 2:
                int mission_success = rand() % 2;
                if(mission_success) {
                    credits += rand() % 50 + 10;
                    printf("Congratulations! You completed the mission and earned %d credits!\n", credits);
                } else {
                    health -= rand() % 10 + 1;
                    printf("Sorry, you failed the mission and lost %d health points.\n", health);
                }
                break;
            case 3:
                health += rand() % 10 + 1;
                printf("You visited the doctor and gained %d health points.\n", health);
                break;
            case 4:
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}