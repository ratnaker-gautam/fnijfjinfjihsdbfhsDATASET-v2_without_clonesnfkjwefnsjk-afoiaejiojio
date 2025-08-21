//GPT-4o-mini DATASET v1.0 Category: Audio processing ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <sndfile.h>

/* Define constants for audio processing */
#define SAMPLE_RATE 44100
#define BUFFER_SIZE 1024
#define FREQUENCY 440.0  // A4 note frequency
#define DURATION 5       // Duration in seconds

/* Function to generate a pure sine wave given frequency, sample rate, and duration */
void generate_sine_wave(double *buffer, double frequency, int sample_rate, int duration) {
    int total_samples = sample_rate * duration;
    for (int i = 0; i < total_samples; i++) {
        buffer[i] = 0.5 * sin(2.0 * M_PI * frequency * ((double)i / sample_rate));  // amplitude of 0.5
    }
}

/* Function to apply a simple fade-in effect */
void apply_fade_in(double *buffer, int sample_rate, int duration) {
    int total_samples = sample_rate * duration;
    for (int i = 0; i < total_samples; i++) {
        if (i < total_samples / 10) {  // Fade-in for the first 10% of the audio
            buffer[i] *= ((double)i / (total_samples / 10));
        }
    }
}

/* Function to save the generated audio to a WAV file */
void save_to_wav(const char *filename, double *buffer, int num_samples) {
    SF_INFO sfinfo;
    sfinfo.format = SF_FORMAT_WAV | SF_FORMAT_FLOAT;
    sfinfo.samplerate = SAMPLE_RATE;
    sfinfo.channels = 1;  // Mono

    SNDFILE *outfile = sf_open(filename, SFM_WRITE, &sfinfo);
    if (!outfile) {
        fprintf(stderr, "Error opening file for writing: %s\n", sf_strerror(NULL));
        exit(1);
    }

    sf_writef_float(outfile, buffer, num_samples);
    sf_close(outfile);
}

int main() {
    /* Set up the buffer and variables */
    int total_samples = SAMPLE_RATE * DURATION;
    double *audio_buffer = (double *)malloc(total_samples * sizeof(double));
    
    if (audio_buffer == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return 1;
    }
    
    /* Generate sine wave */
    generate_sine_wave(audio_buffer, FREQUENCY, SAMPLE_RATE, DURATION);
    
    /* Apply fade-in effect */
    apply_fade_in(audio_buffer, SAMPLE_RATE, DURATION);
    
    /* Save the sine wave to a WAV file */
    save_to_wav("sine_wave.wav", audio_buffer, total_samples);
    
    /* Clean up */
    free(audio_buffer);
    
    printf("Sine wave generated and saved as 'sine_wave.wav'.\n");
    return 0;    
}