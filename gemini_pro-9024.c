//GEMINI-pro DATASET v1.0 Category: Stock market tracker ; Style: Romeo and Juliet
// Where love blooms amidst financial strife,
// A tale of trade, where hearts ignite.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// The fair Verona of the market's sway,
// Where stocks dance like stars in a cosmic display.

typedef struct {
    char name[20];
    float price;
    float change;
} Stock;

// Montague and Capulet, foes in the realm,
// Their stocks collide, like swords in a violent helm.

Stock montague = {"Montague", 100.0f, 0.0f};
Stock capulet = {"Capulet", 110.0f, 0.0f};

// The Nurse, a loyal confidant,
// Tracks the market's pulse, an enigmatic chant.

void update_prices() {
    // Fate's hand draws near, the market's decree,
    // Stocks sway, prices rise and fall, we'll see.

    float r = ((float)rand() / (float)RAND_MAX) * 2.0f - 1.0f;
    montague.price += montague.price * r;
    capulet.price += capulet.price * r;
}

// Romeo and Juliet, star-crossed lovers true,
// Their hearts entwined, their fates entwined anew.

void display_prices() {
    // With bated breath, we watch the stocks unfold,
    // Their love or loss, a story yet untold.

    printf("Montague: %.2f (%.2f%%)\n", montague.price, montague.change * 100.0f);
    printf("Capulet: %.2f (%.2f%%)\n", capulet.price, capulet.change * 100.0f);
}

int main(void) {
    // The play begins, the market's stage set,
    // Will love prevail, or will fate be met?

    srand(time(NULL));
    printf("In fair Verona, where stocks collide,\n");
    printf("Montague and Capulet, their fates divide.\n");

    for (int i = 0; i < 100; i++) {
        update_prices();
        montague.change = (montague.price - 100.0f) / 100.0f;
        capulet.change = (capulet.price - 110.0f) / 110.0f;
        display_prices();
    }

    // The tale unfolds, its bittersweet refrain,
    // Love amidst strife, a timeless pain.

    return 0;
}