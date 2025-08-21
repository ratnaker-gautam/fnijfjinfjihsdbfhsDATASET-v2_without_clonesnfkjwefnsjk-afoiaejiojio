//GEMINI-pro DATASET v1.0 Category: Math exercise ; Style: Cyberpunk
// Neon Nightmares: A Cyberpunk Math Enigma

#include <stdio.h>
#include <stdlib.h>

#define CHROME 1   // Chromeware implant
#define DECK 2   // Cyberdeck interface
#define BIO 3    // Bioware augmentation
#define JADE 4   // JadeNet connection

int main() {
    int cyberware, cyberdeck, bioware, jadenet;

    // Initialize cybernetics
    cyberware = CHROME | DECK | BIO;
    cyberdeck = DECK | JADE;
    bioware = BIO | JADE;
    jadenet = JADE;

    // Connect to the urban grid
    printf("Accessing the Grid...\n");
    printf("Cyberware: 0x%08x\n", cyberware);
    printf("Cyberdeck: 0x%08x\n", cyberdeck);
    printf("Bioware: 0x%08x\n", bioware);
    printf("JadeNet: 0x%08x\n\n", jadenet);

    // Execute math operations
    int gate_a = cyberware & cyberdeck;
    int gate_b = cyberdeck | bioware;
    int mod_c = jadenet % 4;
    int div_d = cyberware / 2;
    
    // Display results on neon screens
    printf("Gate A: 0x%08x\n", gate_a);
    printf("Gate B: 0x%08x\n", gate_b);
    printf("Mod C: %d\n", mod_c);
    printf("Div D: %d\n\n", div_d);

    // Calculate system load
    int load = gate_a + gate_b + mod_c + div_d;
    
    // Check for critical load
    if (load > 100) {
        printf("WARNING: System Overload!\n");
    } else {
        printf("System Load: %d%%\n", load);
    }

    // Disconnect from the grid
    printf("\nExiting the Grid...\n");

    return 0;
}