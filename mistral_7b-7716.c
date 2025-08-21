//MISTRAL-7B DATASET v1.0 Category: Bitwise operations ; Style: post-apocalyptic
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#define SURVIVOR_FLAG 0x01
#define ZOMBIE_FLAG   0x02
#define RADIO_ACTIVE  0x04
#define FOOD_AVAILABLE 0x08
#define WATER_AVAILABLE 0x10
#define SUNLIGHT     0x20
#define TORCH_LIT     0x40
#define GUN_LOADED    0x80

typedef struct Survivor {
    uint8_t status; // Combination of flags: SURVIVOR_FLAG, ZOMBIE_FLAG, RADIO_ACTIVE, FOOD_AVAILABLE, WATER_AVAILABLE, SUNLIGHT, TORCH_LIT, GUN_LOADED
    uint8_t hunger;
    uint8_t thirst;
    char name[32];
} Survivor;

void UpdateSurvivorStatus(Survivor *survivor, bool isZombie, bool radioActive, bool foodAvailable, bool waterAvailable, bool sunlight, bool torchLit, bool gunLoaded) {
    survivor->status = 0;
    if (isZombie) survivor->status |= ZOMBIE_FLAG;
    if (radioActive) survivor->status |= RADIO_ACTIVE;
    if (foodAvailable) survivor->status |= FOOD_AVAILABLE;
    if (waterAvailable) survivor->status |= WATER_AVAILABLE;
    if (sunlight) survivor->status |= SUNLIGHT;
    if (torchLit) survivor->status |= TORCH_LIT;
    if (gunLoaded) survivor->status |= GUN_LOADED;
}

void SurvivorStatusCheck(Survivor survivor) {
    if (survivor.status & SURVIVOR_FLAG) {
        printf("%s is still alive!\n", survivor.name);
        if (survivor.status & FOOD_AVAILABLE) printf("There is food available.\n");
        if (survivor.status & WATER_AVAILABLE) printf("Water is available.\n");
        if (survivor.status & SUNLIGHT) printf("There is sunlight.\n");
        if (survivor.status & TORCH_LIT) printf("Torch is lit.\n");
        if (survivor.status & GUN_LOADED) printf("Gun is loaded.\n");
        if (survivor.status & RADIO_ACTIVE) {
            printf("Radio is active.\n");
            if (survivor.hunger > 50) {
                printf("But %s is starving!\n", survivor.name);
            }
            if (survivor.thirst > 50) {
                printf("And %s is thirsty!\n", survivor.name);
            }
        }
    } else {
        printf("%s has turned into a zombie!\n", survivor.name);
    }
}

int main() {
    Survivor survivor1 = {"John Doe", 0};
    Survivor survivor2 = {"Jane Doe", 0};

    UpdateSurvivorStatus(&survivor1, false, true, true, false, true, false, true);
    UpdateSurvivorStatus(&survivor2, true, false, false, false, false, false, false);

    SurvivorStatusCheck(survivor1);
    SurvivorStatusCheck(survivor2);

    return 0;
}