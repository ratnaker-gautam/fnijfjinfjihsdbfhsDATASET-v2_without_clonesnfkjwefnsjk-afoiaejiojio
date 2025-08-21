//GPT-4o-mini DATASET v1.0 Category: Audio processing ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <sndfile.h>

#define SAMPLE_RATE 44100
#define DURATION 5
#define FREQUENCY 440 // A4 note frequency

void generate_sine_wave(float *buffer, int size, float frequency, float sample_rate) {
    for (int i = 0; i < size; i++) {
        buffer[i] = (float)(0.5 * sin(2 * M_PI * frequency * i / sample_rate));
    }
}

int main() {
    SF_INFO sfinfo;
    sfinfo.frames = SAMPLE_RATE * DURATION;
    sfinfo.samplerate = SAMPLE_RATE;
    sfinfo.channels = 1; // mono
    sfinfo.format = SF_FORMAT_WAV | SF_FORMAT_PCM_16; // Format for WAV file

    // Create an audio buffer
    int size = sfinfo.frames * sfinfo.channels;
    float *buffer = (float*)malloc(size * sizeof(float));
    if (!buffer) {
        fprintf(stderr, "Error allocating memory for audio buffer.\n");
        return 1;
    }

    // Generate a sine wave
    generate_sine_wave(buffer, size, FREQUENCY, SAMPLE_RATE);

    // Open an output WAV file
    SNDFILE *outfile = sf_open("output.wav", SFM_WRITE, &sfinfo);
    if (!outfile) {
        fprintf(stderr, "Error opening output file: %s\n", sf_strerror(NULL));
        free(buffer);
        return 1;
    }

    // Write the buffer to the WAV file
    sf_count_t count = sf_write_float(outfile, buffer, size);
    if (count != size) {
        fprintf(stderr, "Error writing to output file: %s\n", sf_strerror(outfile));
    } else {
        printf("Successfully wrote %lld frames to output.wav\n", count);
    }

    // Close the file and free memory
    sf_close(outfile);
    free(buffer);
    
    return 0;
}