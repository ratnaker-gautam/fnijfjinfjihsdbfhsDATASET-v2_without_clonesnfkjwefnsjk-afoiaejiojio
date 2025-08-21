//LLAMA2-13B DATASET v1.0 Category: Arithmetic ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define TRUE 1
#define FALSE 0

#define LOVE 100
#define HATE -100

#define COUPLE_NAME_LEN 20
#define COUPLE_AGE_LEN 5

struct couple {
    char name[COUPLE_NAME_LEN];
    int age[COUPLE_AGE_LEN];
};

struct gift {
    char name[20];
    int price;
};

int main() {
    struct couple couple[3];
    struct gift gift[3];
    int i, j, k;
    float total_love = 0, total_hate = 0;

    // Initialize couple and gift arrays
    for (i = 0; i < 3; i++) {
        couple[i].name[0] = '\0';
        for (j = 0; j < COUPLE_AGE_LEN; j++) {
            couple[i].age[j] = rand() % 100;
        }
        couple[i].name[COUPLE_NAME_LEN - 1] = '\0';

        gift[i].name[0] = '\0';
        gift[i].price = rand() % 1000;
    }

    // Calculate total love and hate
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            if (couple[i].age[j] == couple[j].age[i]) {
                total_love += LOVE;
                break;
            } else if (couple[i].age[j] > couple[j].age[i]) {
                total_hate += HATE;
                break;
            }
        }
    }

    // Print results
    printf("Total love: %.2f\n", total_love / 3.0);
    printf("Total hate: %.2f\n", total_hate / 3.0);

    // Find the best couple
    int best_couple_index = 0;
    for (i = 1; i < 3; i++) {
        if (total_love > couple[i].age[0] && total_love > couple[i].age[1]) {
            best_couple_index = i;
            break;
        }
    }
    printf("Best couple: %s and %s (%.2f years old)\n",
           couple[best_couple_index].name, couple[best_couple_index].name,
           couple[best_couple_index].age[0] + couple[best_couple_index].age[1]);

    // Find the worst couple
    int worst_couple_index = 0;
    for (i = 1; i < 3; i++) {
        if (total_hate > couple[i].age[0] && total_hate > couple[i].age[1]) {
            worst_couple_index = i;
            break;
        }
    }
    printf("Worst couple: %s and %s (%.2f years old)\n",
           couple[worst_couple_index].name, couple[worst_couple_index].name,
           couple[worst_couple_index].age[0] + couple[worst_couple_index].age[1]);

    return 0;
}