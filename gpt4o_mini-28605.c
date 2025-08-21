//GPT-4o-mini DATASET v1.0 Category: Audio processing ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <sndfile.h>

// Constants for the audio processing
#define SAMPLE_RATE 44100
#define FREQUENCY 440.0   // Frequency of the sine wave (A4)
#define DURATION 5.0      // Duration of the audio in seconds

// Function to generate a sine wave
void generate_sine_wave(float *buffer, int frames, float frequency, float sample_rate) {
    for (int i = 0; i < frames; i++) {
        buffer[i] = 0.5f * sinf(2.0f * M_PI * frequency * ((float)i / sample_rate));  // Amplitude is 0.5
    }
}

// Function to write the audio data to a file
void write_audio_to_file(const char *filename, float *buffer, int frames) {
    SF_INFO sfinfo;
    sfinfo.format = SF_FORMAT_WAV | SF_FORMAT_PCM_16;  // WAV format with 16-bit PCM
    sfinfo.samplerate = SAMPLE_RATE;
    sfinfo.channels = 1;
    
    SNDFILE *outfile = sf_open(filename, SFM_WRITE, &sfinfo);
    if (!outfile) {
        fprintf(stderr, "Error opening output file %s: %s\n", filename, sf_strerror(NULL));
        exit(1);
    }

    sf_writef_float(outfile, buffer, frames);
    sf_close(outfile);
}

int main() {
    int frames = (int)(DURATION * SAMPLE_RATE);
    float *buffer = (float *)malloc(frames * sizeof(float));
    if (!buffer) {
        fprintf(stderr, "Memory allocation failed\n");
        return 1;
    }

    // Generate sine wave
    generate_sine_wave(buffer, frames, FREQUENCY, SAMPLE_RATE);

    // Write to output file
    const char *filename = "sine_wave.wav";
    write_audio_to_file(filename, buffer, frames);

    // Free allocated memory
    free(buffer);

    printf("Sine wave audio has been generated and written to %s\n", filename);
    return 0;
}