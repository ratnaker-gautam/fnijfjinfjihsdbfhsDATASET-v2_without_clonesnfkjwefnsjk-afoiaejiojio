//MISTRAL-7B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <string.h>
#include <ctype.h>

#define ZORKMID_SYMBOL 'Z'
#define ELF_SYMBOL 'E'

typedef struct {
    int count;
    char symbol;
} Entity;

void print_calculation_results(Entity zorkmids, Entity elves, float invasion_probability) {
    printf("Calculation Results:\n");
    printf("Zorkmids: %d %c\n", zorkmids.count, zorkmids.symbol);
    printf("Elves: %d %c\n", elves.count, elves.symbol);
    printf("Invasion Probability: %.2f%%\n", invasion_probability * 100.0);
}

float alien_invasion_probability(Entity zorkmids, Entity elves) {
    float invasion_probability;
    const float zorkmid_threat_level = 3.14159265358979323846;
    const float elf_protection_level = 1.41421356237309554537;
    const float random_factor = 0.1314;

    invasion_probability = pow(zorkmid_threat_level, zorkmids.count) * pow(elf_protection_level, elves.count);
    invasion_probability *= random_factor;

    return invasion_probability;
}

int main() {
    Entity zorkmids, elves;
    srand(time(NULL));

    printf("Welcome, Human! Today is the day we find out if the Zorkmids or Elves will invade!\n");
    printf("Enter the number of Zorkmids: ");
    scanf("%d", &zorkmids.count);
    zorkmids.symbol = ZORKMID_SYMBOL;

    printf("Enter the number of Elves: ");
    scanf("%d", &elves.count);
    elves.symbol = ELF_SYMBOL;

    float invasion_probability = alien_invasion_probability(zorkmids, elves);

    print_calculation_results(zorkmids, elves, invasion_probability);

    if (invasion_probability > 0.5) {
        printf("The invasion is imminent! Hide and seek cover!\n");
    } else {
        printf("The invasion is unlikely. For now, enjoy the peace!\n");
    }

    return 0;
}