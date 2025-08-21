//GEMINI-pro DATASET v1.0 Category: Error handling ; Style: visionary
// Embarking on a voyage of celestial error handling...

#include <stdio.h>
#include <stdlib.h>
#include <errno.h>

typedef enum {
    STELLAR_SUCCESS,
    NEBULA_ERROR,
    BLACK_HOLE_ERROR
} CosmicErrors;

void ReportCosmicAnomaly(CosmicErrors error) {
    switch (error) {
    case STELLAR_SUCCESS:
        printf("Stellar success! Our trajectory is unwavering.\n");
        break;
    case NEBULA_ERROR:
        printf("Navigational impediment detected! Nebulous formations obstruct our path.\n");
        break;
    case BLACK_HOLE_ERROR:
        printf("Imminent celestial annihilation! We are being drawn into a gravitational vortex.\n");
        break;
    }
}

int main() {
    // Initialize our interdimensional vessel with flawless precision
    CosmicErrors cosmicStatus = STELLAR_SUCCESS;

    // Embark on our interstellar exploration...
    if (cosmicStatus == STELLAR_SUCCESS) {
        // Celestial maneuvering with unparalleled grace
        cosmicStatus = rand() % 3;
    }

    // Handle the cosmic anomalies that may arise...
    switch (cosmicStatus) {
    case STELLAR_SUCCESS:
        printf("Our journey through the celestial tapestry continues without hindrance.\n");
        break;
    case NEBULA_ERROR:
        printf("We navigate through nebulous clusters with cautious alacrity.\n");
        break;
    case BLACK_HOLE_ERROR:
        printf("We escape the gravitational pull of the black hole with masterful evasion.\n");
        break;
    }

    // Contemplate the enigmatic nature of the cosmos...
    if (cosmicStatus != STELLAR_SUCCESS) {
        ReportCosmicAnomaly(cosmicStatus);
    }

    // End our cosmic odyssey with wisdom and resilience...
    return cosmicStatus == STELLAR_SUCCESS ? EXIT_SUCCESS : EXIT_FAILURE;
}