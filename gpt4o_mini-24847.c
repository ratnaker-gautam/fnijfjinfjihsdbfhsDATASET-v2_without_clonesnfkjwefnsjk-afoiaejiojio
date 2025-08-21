//GPT-4o-mini DATASET v1.0 Category: Audio processing ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <sndfile.h>
#include <stdint.h>
#include <math.h>

#define MAX_AUDIO_SAMPLES 44100 // A second's worth of samples at CD quality
#define SINE_AMPLITUDE 0.5 // Maximum amplitude for sine wave
#define SAMPLE_RATE 44100 // CD quality sample rate

// Function Declarations
void generateSineWave(float *buffer, int length, float frequency);
void applyFunnyEffect(float *buffer, int length);
void writeOutput(const char *filename, float *buffer, int length);

// Main function
int main(void) {
    float *audioBuffer; // Where all the music is stored (and possibly a few secrets)
    int numSamples = MAX_AUDIO_SAMPLES; // Listening to a second of audio (in seconds, not hours!)

    // Allocate memory for the audio buffer
    audioBuffer = (float *)malloc(numSamples * sizeof(float));
    if (audioBuffer == NULL) {
        fprintf(stderr, "Oops! Out of memory! Seems like I bought too many donuts...\n");
        return 1;
    }

    // Generate a sine wave at a frequency of 440 Hz (that’s the A note for music folks!)
    generateSineWave(audioBuffer, numSamples, 440.0f);
    
    // Now let's mess with that audio buffer! Time for the funny stuff!
    applyFunnyEffect(audioBuffer, numSamples);
    
    // Write the output to a file called "funny_output.wav"
    writeOutput("funny_output.wav", audioBuffer, numSamples);

    // Clean up the memory (like cleaning after a messy party)
    free(audioBuffer); 
    printf("Done! You have produced a fantastic funny sound file called 'funny_output.wav'.\n");
    return 0;
}

// Function to generate a sine wave
void generateSineWave(float *buffer, int length, float frequency) {
    for (int i = 0; i < length; i++) {
        buffer[i] = SINE_AMPLITUDE * sinf(2.0f * M_PI * frequency * (i / (float)SAMPLE_RATE));
    }
}

// Function to apply a funny effect (like tickling a music note) 
void applyFunnyEffect(float *buffer, int length) {
    for (int i = 0; i < length; i++) {
        // Let's add a funny reverb effect by combining the current sample with the previous one,
        // like catching up with an old friend but adding a twist!
        buffer[i] += (i > 0) ? 0.3f * buffer[i - 1] : 0; // Previous sample adds to current (who should win?)
        
        // And let's just stretch our audio a little bit, because why not? 
        // (Only the cool sounds get stretched, so we will leave them!)
        if (i % 1000 == 0) {
            buffer[i] *= 1.5f; // It’s like going to the gym, but for sound waves!
        }
        
        // Ensure values stay between -1 and 1 (unless they fall into a black hole!)
        if (buffer[i] > 1.0f) buffer[i] = 1.0f;
        if (buffer[i] < -1.0f) buffer[i] = -1.0f;
    }
}

// Function to write the samples to a WAV file
void writeOutput(const char *filename, float *buffer, int length) {
    SF_INFO sfinfo;
    sfinfo.frames = length;
    sfinfo.samplerate = SAMPLE_RATE;
    sfinfo.channels = 1; // Mono! You can convince it to be stereo, but what a party that’d be!
    sfinfo.format = SF_FORMAT_WAV | SF_FORMAT_FLOAT; // We write it down in waves and floats!

    SNDFILE *outfile = sf_open(filename, SFM_WRITE, &sfinfo);
    if (!outfile) {
        fprintf(stderr, "Oh no! Failed to open output file to write.\n");
        return; // No need to cry, let's just exit gently.
    }

    // Write the buffer to the output file
    sf_write_float(outfile, buffer, length);
    sf_close(outfile); // Close that file like closing a book after a juicy story!
}