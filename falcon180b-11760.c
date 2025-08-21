//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CONSPIRACY_LENGTH 1000

typedef struct {
    char *name;
    char *description;
} ConspiracyTheory;

ConspiracyTheory generate_conspiracy_theory(void) {
    ConspiracyTheory theory;
    theory.name = malloc(MAX_CONSPIRACY_LENGTH * sizeof(char));
    theory.description = malloc(MAX_CONSPIRACY_LENGTH * sizeof(char));

    srand(time(NULL));
    int theory_type = rand() % 3;

    switch (theory_type) {
        case 0:
            sprintf(theory.name, "The Montague-Capulet Cover-Up");
            sprintf(theory.description, "It is believed by some that the tragic ending of Romeo and Juliet was not a mere coincidence, but rather an elaborate cover-up orchestrated by the feuding families of Montague and Capulet. The theory suggests that the two families conspired together to end the lives of their children in order to put an end to their long-standing feud once and for all.");
            break;
        case 1:
            sprintf(theory.name, "The Friar's Deception");
            sprintf(theory.description, "This conspiracy theory posits that Friar Laurence, the well-intentioned priest who secretly marries Romeo and Juliet, may have had ulterior motives. Some believe that he deliberately allowed the young couple to marry in order to create chaos within the city of Verona, thus giving him more power and influence over its citizens.");
            break;
        case 2:
            sprintf(theory.name, "The Apothecary's Poison Plot");
            sprintf(theory.description, "According to this theory, the apothecary who sells Romeo the poison he uses to kill himself was actually working under the orders of someone else – possibly a member of one of the feuding families. It is said that the apothecary was promised wealth and power in exchange for his cooperation, and that he played a key role in bringing about the tragic end of Romeo and Juliet.");
            break;
        default:
            sprintf(theory.name, "Unknown Theory");
            sprintf(theory.description, "A mysterious and unknown conspiracy theory surrounding the events of Romeo and Juliet.");
            break;
    }

    return theory;
}

void print_conspiracy_theory(ConspiracyTheory theory) {
    printf("Conspiracy Theory: %s\n", theory.name);
    printf("Description: %s\n", theory.description);
}

int main() {
    ConspiracyTheory theory = generate_conspiracy_theory();
    print_conspiracy_theory(theory);

    free(theory.name);
    free(theory.description);

    return 0;
}