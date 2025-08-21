//MISTRAL-7B DATASET v1.0 Category: Bitwise operations ; Style: Cyberpunk
#include <stdio.h>
#include <stdint.h>

#define CYBER_BIT_MAGIC 0xBADC0FFEEU

typedef union cyber_chip {
    uint32_t reg;
    struct {
        uint8_t overclock : 1;
        uint8_t hacking : 1;
        uint8_t shield : 1;
        uint8_t neon : 1;
        uint8_t data_bus : 7;
    } bits;
} cyber_chip;

void cyber_chip_set_hacking(cyber_chip* chip, uint8_t value) {
    chip->bits.hacking = value;
    chip->reg = chip->reg & ~(1 << 1) | (value << 1);
}

void cyber_chip_toggle_overclock(cyber_chip* chip) {
    chip->bits.overclock = !chip->bits.overclock;
    chip->reg = chip->reg ^ CYBER_BIT_MAGIC;
}

int main() {
    cyber_chip my_chip = { .reg = 0 };

    printf("Initial Chip State:\n");
    print_bits(&my_chip);

    printf("\n\nSetting Hacking to 1:\n");
    cyber_chip_set_hacking(&my_chip, 1);
    print_bits(&my_chip);

    printf("\n\nToggling Overclock:\n");
    cyber_chip_toggle_overclock(&my_chip);
    print_bits(&my_chip);

    printf("\n\nInitializing a new chip with Overclock enabled:\n");
    cyber_chip new_chip = { .reg = CYBER_BIT_MAGIC };
    print_bits(&new_chip);

    return 0;
}

void print_bits(const cyber_chip* chip) {
    printf("Register: 0x%08X\n", chip->reg);
    printf("Overclock: %s\n", chip->bits.overclock ? "Enabled" : "Disabled");
    printf("Hacking: %s\n", chip->bits.hacking ? "Enabled" : "Disabled");
    printf("Shield: %s\n", chip->bits.shield ? "Enabled" : "Disabled");
    printf("Neon: %s\n", chip->bits.neon ? "Enabled" : "Disabled");
    printf("Data Bus: 0x%02X\n", chip->bits.data_bus);
}