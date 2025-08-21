//GEMINI-pro DATASET v1.0 Category: Error handling ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// A tale of two lovers, yearning for each other's embrace
typedef struct {
    char *name;
    int age;
} Lover;

// The heart of the matter: linking two lovers together
Lover *connectLovers(Lover *lover1, Lover *lover2) {
    if (lover1 == NULL || lover2 == NULL) {
        // Alas, love cannot blossom in the absence of lovers
        fprintf(stderr, "Error: Lovers cannot be null. Love's flame flickers out.\n");
        return NULL;
    } else if (strcmp(lover1->name, lover2->name) == 0) {
        // A tragic twist: self-love is a bittersweet path
        fprintf(stderr, "Warning: Lovers cannot be the same person. Love's embrace must be shared.\n");
        return NULL;
    } else if (lover1->age < 18 || lover2->age < 18) {
        // A somber note: love's blossoming must wait for maturity
        fprintf(stderr, "Error: Lovers must be at least 18 years of age. Love's embrace must be lawful.\n");
        return NULL;
    }
    // The stars align, and love's bond is forged
    Lover *couple = malloc(sizeof(Lover));
    couple->name = strcat(lover1->name, " and ");
    couple->name = strcat(couple->name, lover2->name);
    couple->age = (lover1->age + lover2->age) / 2;
    fprintf(stdout, "Love's embrace: %s, age %d\n", couple->name, couple->age);
    return couple;
}

int main(void) {
    // Characters in our tale of love and woe
    Lover romeo = {"Romeo", 20};
    Lover juliet = {"Juliet", 17};
    Lover narcissus = {"Narcissus", 19};

    // The heart's desire: connecting our lovers
    Lover *starCrossed = connectLovers(&romeo, &juliet);
    if (starCrossed == NULL) {
        // A tragic end: fate's cruel hand intervenes
        fprintf(stderr, "Error: Love's embrace cannot be forged. Fate's decree is harsh.\n");
        return EXIT_FAILURE;
    }

    // A twist of fate: narcissus's self-love
    Lover *selfAbsorbed = connectLovers(&narcissus, &narcissus);
    if (selfAbsorbed == NULL) {
        // A cautionary tale: self-love has its limits
        fprintf(stderr, "Warning: Love's embrace cannot be self-contained. Love's flame needs a spark.\n");
    }

    // The final curtain: freeing our characters from love's embrace
    free(starCrossed->name);
    free(starCrossed);
    free(selfAbsorbed->name);
    free(selfAbsorbed);

    return EXIT_SUCCESS;
}