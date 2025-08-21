//MISTRAL-7B DATASET v1.0 Category: Bitwise operations ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

#define LOVE_BIT 0x01
#define HATE_BIT 0x02
#define FEUD_BIT 0x04
#define POISON_BIT 0x08
#define DAGGER_BIT 0x10

typedef uint32_t house_status;
typedef struct {
    house_status montague_status;
    house_status capulet_status;
} family_status;

void print_house_status(house_status status) {
    printf("Montague: ");
    bool has_love = (status & LOVE_BIT) != 0;
    bool has_hate = (status & HATE_BIT) != 0;
    bool has_feud = (status & FEUD_BIT) != 0;
    bool is_poisoned = (status & POISON_BIT) != 0;
    bool has_dagger = (status & DAGGER_BIT) != 0;

    if (has_love) printf("Love\n");
    if (has_hate) printf("Hate\n");
    if (has_feud) printf("Feud\n");
    if (is_poisoned) printf("Poisoned\n");
    if (has_dagger) printf("Dagger\n");
    else printf("Peace\n");
}

void montague_receives_letter(family_status* family_status) {
    house_status montague_status = family_status->montague_status;

    montague_status |= POISON_BIT;
    montague_status |= DAGGER_BIT;

    printf("Montague receives letter, now:\n");
    print_house_status(montague_status);
}

void capulet_confers_blessing(family_status* family_status) {
    house_status capulet_status = family_status->capulet_status;

    capulet_status &= ~(HATE_BIT | FEUD_BIT);
    capulet_status |= LOVE_BIT;

    printf("Capulet confers blessing, now:\n");
    print_house_status(capulet_status);
}

int main() {
    family_status montague_capulet = {0};

    montague_capulet.montague_status |= HATE_BIT;
    montague_capulet.montague_status |= FEUD_BIT;

    printf("Initial status:\n");
    print_house_status(montague_capulet.montague_status);

    printf("\nMontague receives letter:\n");
    montague_receives_letter(&montague_capulet);

    printf("\nCapulet confers blessing:\n");
    capulet_confers_blessing(&montague_capulet);

    return 0;
}