//GPT-4o-mini DATASET v1.0 Category: Audio processing ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <math.h>
#include <sndfile.h>

#define SAMPLE_RATE 44100
#define DURATION 2 // seconds
#define FREQUENCY 440 // A4
#define MAX_SOUND_LENGTH (SAMPLE_RATE * DURATION)

void generate_silly_sound(float *buffer, int length, float frequency) {
    for(int i = 0; i < length; ++i) {
        // Generate a sine wave, but add a twist. Let's be silly!
        buffer[i] = 0.5f * sin((2.0f * M_PI * frequency * i) / SAMPLE_RATE);
        // Add a funny twist every 441 samples (1 beat)
        if (i % 441 == 0) {
            buffer[i] *= (rand() % 10 > 5) ? 1.5f : -1.5f; 
        }
    }
}

void make_it_funny() {
    printf("Making funny sound! \n");
    printf("Proceeding to invoke the mystical powers of sound waves...\n");
    sleep(2);
    printf("Waves are being tamed...\n");
    sleep(2);
    printf("Let the silliness begin!\n");
}

int main() {
    float *buffer = malloc(MAX_SOUND_LENGTH * sizeof(float));
    if (buffer == NULL) {
        fprintf(stderr, "Memory allocation failed!\n");
        return 1;
    }

    make_it_funny();
    generate_silly_sound(buffer, MAX_SOUND_LENGTH, FREQUENCY);

    // Prepare to save the sound to a file
    SF_INFO sfinfo;
    sfinfo.frames = MAX_SOUND_LENGTH;
    sfinfo.samplerate = SAMPLE_RATE;
    sfinfo.channels = 1; // Mono
    sfinfo.format = SF_FORMAT_WAV | SF_FORMAT_PCM_16;

    SNDFILE *outfile = sf_open("funny_sound.wav", SFM_WRITE, &sfinfo);
    if (outfile == NULL) {
        fprintf(stderr, "Failed to open output file.\n");
        free(buffer);
        return 1;
    }

    // Write the sound buffer to the file
    sf_writef_float(outfile, buffer, MAX_SOUND_LENGTH);
    sf_close(outfile);

    printf("Funny sound has been generated and saved as 'funny_sound.wav'.\n");
    printf("Feel free to play it to your friends and watch them giggle!\n");
    
    free(buffer);
    
    return 0;
}