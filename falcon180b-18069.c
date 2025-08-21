//Falcon-180B DATASET v1.0 Category: Audio processing ; Style: Sherlock Holmes
#include <stdio.h>
#include <math.h>

#define PI 3.14159265359
#define MAX_SAMPLES 1000
#define MAX_FREQ 1000
#define MAX_AMP 1000

typedef struct {
    int freq;
    double amp;
} tone_t;

tone_t tones[MAX_SAMPLES];
int num_tones = 0;

void add_tone(int freq, double amp) {
    if (num_tones >= MAX_SAMPLES) {
        printf("Error: Maximum number of tones reached.\n");
        return;
    }

    tones[num_tones] = (tone_t) {.freq = freq,.amp = amp};
    num_tones++;
}

void generate_wave(double *data, int len) {
    double sample_rate = 44100;
    int i;

    for (i = 0; i < len; i++) {
        double t = (double)i / sample_rate;
        double sum = 0;

        for (int j = 0; j < num_tones; j++) {
            double freq = tones[j].freq;
            double amp = tones[j].amp;

            sum += amp * sin(2 * PI * freq * t);
        }

        data[i] = sum;
    }
}

int main() {
    add_tone(440, 0.5);
    add_tone(880, 0.25);

    double data[MAX_SAMPLES];
    generate_wave(data, MAX_SAMPLES);

    printf("Generated wave:\n");

    for (int i = 0; i < MAX_SAMPLES; i++) {
        printf("%f\n", data[i]);
    }

    return 0;
}