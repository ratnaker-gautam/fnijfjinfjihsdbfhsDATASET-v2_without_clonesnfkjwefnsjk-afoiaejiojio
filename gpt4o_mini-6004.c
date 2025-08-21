//GPT-4o-mini DATASET v1.0 Category: Audio processing ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <sndfile.h>

#define MAX_BUFFER_SIZE 1024
#define SAMPLE_RATE 44100
#define FREQUENCY 440.0 // Frequency in Hz for a basic sine wave
#define DURATION 5.0 // Duration in seconds

void generate_sine_wave(double *buffer, int length, double frequency, double sample_rate) {
    for (int i = 0; i < length; i++) {
        buffer[i] = 0.5 * sin((2.0 * M_PI * frequency * i) / sample_rate); // Scale by 0.5 for amplitude
    }
}

int main() {
    // Open an output file to save our generated audio
    SF_INFO sfinfo;
    sfinfo.format = SF_FORMAT_WAV | SF_FORMAT_PCM_16;
    sfinfo.channels = 1; // mono
    sfinfo.samplerate = SAMPLE_RATE;

    // Calculate total samples
    int total_samples = (int)(DURATION * SAMPLE_RATE);
    double *buffer = (double *)malloc(total_samples * sizeof(double));
    if (buffer == NULL) {
        fprintf(stderr, "Failed to allocate memory for audio buffer\n");
        return 1;
    }

    // Generate a sine wave
    generate_sine_wave(buffer, total_samples, FREQUENCY, SAMPLE_RATE);

    // Create and open a new sound file
    SNDFILE *outfile = sf_open("sine_wave.wav", SFM_WRITE, &sfinfo);
    if (outfile == NULL) {
        fprintf(stderr, "Error opening output file: %s\n", sf_strerror(NULL));
        free(buffer);
        return 1;
    }

    // Write the data to the file
    sf_count_t frames_written = sf_writef_double(outfile, buffer, total_samples);
    if (frames_written != total_samples) {
        fprintf(stderr, "Error writing data to file\n");
        sf_close(outfile);
        free(buffer);
        return 1;
    }

    // Clean up
    sf_close(outfile);
    free(buffer);

    printf("Sine wave audio file generated: sine_wave.wav\n");
    return 0;
}