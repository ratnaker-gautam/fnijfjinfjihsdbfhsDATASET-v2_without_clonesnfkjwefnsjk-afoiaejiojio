//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

typedef struct {
    char *name;
    char *description;
} conspiracy_theory_t;

conspiracy_theory_t *generate_conspiracy_theory(void) {
    conspiracy_theory_t *theory = malloc(sizeof(conspiracy_theory_t));
    if (!theory) {
        fprintf(stderr, "Error: Failed to allocate memory for conspiracy theory.\n");
        exit(1);
    }

    srand(time(NULL));
    int theory_type = rand() % 3;

    switch (theory_type) {
        case 0:
            theory->name = "Flat Earth";
            theory->description = "The Earth is actually flat and all evidence to the contrary is a government conspiracy.";
            break;
        case 1:
            theory->name = "Moon Landing Hoax";
            theory->description = "The Apollo moon landings were faked by the US government in order to win the Space Race against the Soviet Union.";
            break;
        case 2:
            theory->name = "Lizard People";
            theory->description = "The world is secretly controlled by a race of shape-shifting reptilian aliens.";
            break;
        default:
            fprintf(stderr, "Error: Invalid theory type.\n");
            exit(1);
    }

    return theory;
}

void print_conspiracy_theory(const conspiracy_theory_t *theory) {
    printf("Conspiracy Theory: %s\n", theory->name);
    printf("Description: %s\n", theory->description);
}

void free_conspiracy_theory(conspiracy_theory_t *theory) {
    free(theory->name);
    free(theory->description);
    free(theory);
}

int main(void) {
    conspiracy_theory_t *theory = generate_conspiracy_theory();
    print_conspiracy_theory(theory);
    free_conspiracy_theory(theory);

    return 0;
}