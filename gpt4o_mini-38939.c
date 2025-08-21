//GPT-4o-mini DATASET v1.0 Category: Audio processing ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <sndfile.h>

#define BUFFER_SIZE 1024
#define SAMPLE_RATE 44100
#define FREQUENCY 440

// Function to apply a sine wave oscillator to the PCM data
void apply_sine_wave(float *buffer, int frames, float frequency, float amplitude) {
    for (int i = 0; i < frames; i++) {
        buffer[i] += amplitude * sinf(2.0f * M_PI * frequency * (i / (float)SAMPLE_RATE));
    }
}

// Function to create a simple envelope
void apply_envelope(float *buffer, int frames, float attack, float sustain, float release) {
    float attack_step = 1.0f / (attack * SAMPLE_RATE);
    float release_step = 1.0f / (release * SAMPLE_RATE);
    float envelope = 0.0f;

    // Attack phase
    for (int i = 0; i < (attack * SAMPLE_RATE); i++) {
        if (i < frames) {
            envelope += attack_step;
            if (envelope > 1.0f) envelope = 1.0f;
            buffer[i] *= envelope;
        }
    }
    
    // Sustain phase
    for (int i = (attack * SAMPLE_RATE); i < (attack + sustain) * SAMPLE_RATE; i++) {
        if (i < frames) {
            buffer[i] *= envelope; // Maintain full envelope
        }
    }
    
    // Release phase
    for (int i = (attack + sustain) * SAMPLE_RATE; i < frames; i++) {
        envelope -= release_step;
        if (envelope < 0.0f) envelope = 0.0f;
        buffer[i] *= envelope;
    }
}

// Main function to read, process, and write audio data
int main(int argc, char *argv[]) {
    if (argc < 3) {
        fprintf(stderr, "Usage: %s <input file> <output file> [frequency] [amplitude] [attack] [sustain] [release]\n", argv[0]);
        return 1;
    }

    const char *input_file = argv[1];
    const char *output_file = argv[2];
    
    float frequency = (argc >= 4) ? atof(argv[3]) : FREQUENCY;
    float amplitude = (argc >= 5) ? atof(argv[4]) : 0.5f; // Default amplitude
    float attack = (argc >= 6) ? atof(argv[5]) : 0.1f;   // 100ms
    float sustain = (argc >= 7) ? atof(argv[6]) : 0.5f;  // 0.5s
    float release = (argc >= 8) ? atof(argv[7]) : 0.2f;   // 200ms

    SNDFILE *in_file, *out_file;
    SF_INFO sf_info;
    float *buffer;

    // Open input audio file
    in_file = sf_open(input_file, SFM_READ, &sf_info);
    if (!in_file) {
        fprintf(stderr, "Error opening input file: %s\n", sf_strerror(NULL));
        return 1;
    }
    
    // Allocate buffer for audio frames
    buffer = (float *)malloc(BUFFER_SIZE * sizeof(float));
    if (!buffer) {
        fprintf(stderr, "Error allocating memory.\n");
        sf_close(in_file);
        return 1;
    }

    // Create output audio file
    out_file = sf_open(output_file, SFM_WRITE, &sf_info);
    if (!out_file) {
        fprintf(stderr, "Error creating output file: %s\n", sf_strerror(NULL));
        free(buffer);
        sf_close(in_file);
        return 1;
    }

    // Process audio frames
    int read_count;
    while ((read_count = sf_readf_float(in_file, buffer, BUFFER_SIZE)) > 0) {
        apply_sine_wave(buffer, read_count, frequency, amplitude);
        apply_envelope(buffer, read_count, attack, sustain, release);
        
        sf_writef_float(out_file, buffer, read_count);
    }

    // Cleanup
    free(buffer);
    sf_close(in_file);
    sf_close(out_file);
    
    printf("Processing complete. Output saved to %s\n", output_file);
    return 0;
}