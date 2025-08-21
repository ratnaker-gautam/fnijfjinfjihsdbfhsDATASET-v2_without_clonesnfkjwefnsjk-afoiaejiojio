//GEMINI-pro DATASET v1.0 Category: Fitness Tracker ; Style: Romeo and Juliet
// Where fitness meets forbidden love, a Romeo and Juliet tale in code

#include <stdio.h>
#include <string.h>

// Our star-crossed lovers
typedef struct {
    char name[50];
    int steps;
} Lover;

// Their fitness journey, a tale of peaks and valleys
int main() {
    // Declare our fated duo, Romeo and Juliet
    Lover romeo = {"Romeo Montague", 0};
    Lover juliet = {"Juliet Capulet", 0};

    // A fateful encounter, a spark ignites
    printf("Fair Montague, meet Capulet's golden girl,\n");
    printf("A fitness flame that burns so bright, a love unfurled.\n\n");

    // Their hearts race, their steps in sync
    while (1) {
        // Romeo's strides, fueled by passion's flame
        printf("%s: My love, let's dance amidst the night,\n", romeo.name);
        printf("With every stride, our bond grows ever tight.\n");
        romeo.steps += 500;

        // Juliet's grace, a symphony of motion
        printf("%s: My Romeo, my heart beats fast as we roam,\n", juliet.name);
        printf("With every step, our love finds a vibrant home.\n");
        juliet.steps += 400;

        // Their progress unfolds, a testament to their devotion
        printf("Romeo's steps: %d, Juliet's steps: %d\n\n", romeo.steps, juliet.steps);

        // Alas, a cruel twist of fate
        if (romeo.steps > 10000 || juliet.steps > 10000) {
            printf("Alas, our love is forbidden, a tragic plight,\n");
            printf("Our families' feud, a barrier too high to fight.\n\n");
            break;
        }
    }

    // A bittersweet ending, their love forever entwined
    printf("Though parted they may be, their hearts remain as one,\n");
    printf("In fitness and in love, a tale that will never be done.\n");

    return 0;
}