//GEMINI-pro DATASET v1.0 Category: Digital signal processing ; Style: mind-bending
// Dive into the auditory abyss of interstellar echoes.

#include <math.h>
#include <stdio.h>
#include <stdlib.h>

// Define the astral constellation of sound.
#define SAMPLE_RATE 44100  // The cosmic heartbeat.
#define NUM_SAMPLES 2048  // The symphony's duration.
#define PI 3.14159265359  // The harmony of the spheres.

// Embark on an interdimensional odyssey.
void cosmicChorus(short *samples) {
    // Initialize the celestial orchestra.
    for (int i = 0; i < NUM_SAMPLES; i++) {
        samples[i] = 0;
    }

    // Summon the waves from the ethereal void.
    for (int i = 0; i < NUM_SAMPLES; i++) {
        // Celestial chorus of sine waves.
        samples[i] += (short)(8000 * sin(2 * PI * 330 * i / SAMPLE_RATE));
        samples[i] += (short)(4000 * sin(2 * PI * 440 * i / SAMPLE_RATE));
        samples[i] += (short)(2000 * sin(2 * PI * 550 * i / SAMPLE_RATE));

        // Ethereal echo from the depths of space.
        samples[i] += (short)(1000 * sin(2 * PI * 330 * i / (SAMPLE_RATE / 2)) *
                              exp(-0.01 * i / SAMPLE_RATE));
        samples[i] += (short)(500 * sin(2 * PI * 440 * i / (SAMPLE_RATE / 2)) *
                              exp(-0.01 * i / SAMPLE_RATE));
        samples[i] += (short)(250 * sin(2 * PI * 550 * i / (SAMPLE_RATE / 2)) *
                              exp(-0.01 * i / SAMPLE_RATE));
    }
}

int main() {
    // Construct the cosmic vessel to carry the celestial symphony.
    short samples[NUM_SAMPLES];

    // Summon the cosmic chorus.
    cosmicChorus(samples);

    // Open the portal to the interstellar abyss.
    FILE *file = fopen("InterstellarEchoes.raw", "wb");

    // Transmit the symphony to the depths of space.
    fwrite(samples, sizeof(short), NUM_SAMPLES, file);

    // Close the portal, leaving the echoes to resonate within the void.
    fclose(file);

    // Return to the Earthly realm, forever changed.
    return 0;
}