//Falcon2-11B DATASET v1.0 Category: Periodic Table Quiz ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    char symbol[3];
    char name[20];
    char group[3];
    char period[2];
    char atomic_mass[5];
    char electron_configuration[12];
} PeriodicTable;

PeriodicTable table[7] = {
    {"H", "Hydrogen", "1", "1", "1.008", "1s1"},
    {"He", "Helium", "2", "2", "4.002", "1s2"},
    {"Li", "Lithium", "3", "3", "6.941", "1s22s1"},
    {"Be", "Beryllium", "4", "4", "9.012", "1s22s22p1"},
    {"B", "Boron", "5", "5", "10.81", "1s22s22p2"},
    {"C", "Carbon", "6", "6", "12.01", "1s22s22p2"},
    {"N", "Nitrogen", "7", "7", "14.01", "1s22s22p3"},
};

int main() {
    int choice, correct_choice;
    int score = 0;
    srand(time(NULL));

    printf("Welcome to the Periodic Table Quiz!\n");
    printf("Choose a group to start the quiz: \n");

    for (int i = 0; i < 7; i++) {
        printf("%d. Group %c%c%c\n", i+1, table[i].group[0], table[i].group[1], table[i].group[2]);
    }

    while (1) {
        printf("Enter your choice: ");
        scanf("%d", &choice);

        if (choice <= 0 || choice > 7) {
            printf("Invalid choice!\n");
            continue;
        }

        printf("Group %c%c%c\n", table[choice-1].group[0], table[choice-1].group[1], table[choice-1].group[2]);
        printf("Guess the symbol, name, group, period, and atomic mass of the element in Group %c%c%c:\n", table[choice-1].group[0], table[choice-1].group[1], table[choice-1].group[2]);

        printf("Symbol: ");
        scanf("%s", table[choice-1].symbol);
        printf("Name: ");
        scanf("%s", table[choice-1].name);
        printf("Group: ");
        scanf("%s", table[choice-1].group);
        printf("Period: ");
        scanf("%s", table[choice-1].period);
        printf("Atomic Mass: ");
        scanf("%s", table[choice-1].atomic_mass);

        correct_choice = table[choice-1].symbol;
        printf("Correct!\n");

        if (strcmp(correct_choice, table[choice-1].symbol) == 0) {
            score++;
            printf("Correct!\n");
        } else {
            printf("Incorrect!\n");
        }

        printf("Your score is: %d\n", score);
        printf("Play again? (Y/N): ");
        char play_again;
        scanf("%c", &play_again);

        if (play_again!= 'Y' && play_again!= 'y') {
            printf("Thanks for playing!\n");
            break;
        }
    }

    return 0;
}