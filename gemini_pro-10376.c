//GEMINI-pro DATASET v1.0 Category: Audio processing ; Style: imaginative
// "The Music of the Spheres"
// A celestial symphony played through the medium of audio.

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <portaudio.h>

#define SAMPLE_RATE (44100)
#define FRAMES_PER_BUFFER (512)

typedef struct {
    // Parameters for our celestial orchestra.
    double frequency;    // The frequency of the current celestial body.
    double amplitude;    // The amplitude of the current celestial body.
    double phase;        // The phase of the current celestial body.
} CelestialBody;

// The array of celestial bodies that make up our orchestra.
CelestialBody orchestra[] = {
    {261.63, 0.5, 0.0},  // C4
    {293.66, 0.4, 0.0},  // D4
    {329.63, 0.3, 0.0},  // E4
    {349.23, 0.2, 0.0},  // F4
    {392.00, 0.1, 0.0},  // G4
    {440.00, 0.05, 0.0}, // A4
    {493.88, 0.025, 0.0}  // B4
};

// The number of celestial bodies in our orchestra.
#define NUM_BODIES (sizeof(orchestra) / sizeof(CelestialBody))

// The callback function that generates the audio data.
static int callback(const void *inputBuffer, void *outputBuffer,
                    unsigned long framesPerBuffer,
                    const PaStreamCallbackTimeInfo* timeInfo,
                    PaStreamCallbackFlags statusFlags,
                    void *userData)
{
    // Cast the user data to a CelestialBody pointer.
    CelestialBody *bodies = (CelestialBody *)userData;

    // Get the output buffer as a float array.
    float *out = (float *)outputBuffer;

    // Generate the audio data.
    for (unsigned long i = 0; i < framesPerBuffer; i++) {
        // Initialize the output sample to zero.
        *out = 0.0f;

        // Iterate over the celestial bodies.
        for (int j = 0; j < NUM_BODIES; j++) {
            // Add the current body's contribution to the output sample.
            *out += bodies[j].amplitude * sin(2 * M_PI * bodies[j].frequency * i / SAMPLE_RATE + bodies[j].phase);
        }

        // Increment the output buffer.
        out++;
    }

    // Return success.
    return paContinue;
}

int main(int argc, char **argv)
{
    // Initialize PortAudio.
    PaError err = Pa_Initialize();
    if (err != paNoError) {
        fprintf(stderr, "Error initializing PortAudio: %s\n", Pa_GetErrorText(err));
        return 1;
    }

    // Open an audio stream.
    PaStream *stream;
    err = Pa_OpenDefaultStream(&stream, 0, 1, paFloat32, SAMPLE_RATE, FRAMES_PER_BUFFER, callback, orchestra);
    if (err != paNoError) {
        fprintf(stderr, "Error opening audio stream: %s\n", Pa_GetErrorText(err));
        Pa_Terminate();
        return 1;
    }

    // Start the audio stream.
    err = Pa_StartStream(stream);
    if (err != paNoError) {
        fprintf(stderr, "Error starting audio stream: %s\n", Pa_GetErrorText(err));
        Pa_CloseStream(stream);
        Pa_Terminate();
        return 1;
    }

    // Wait for the user to press a key.
    printf("Press any key to stop the music of the spheres...\n");
    getchar();

    // Stop the audio stream.
    err = Pa_StopStream(stream);
    if (err != paNoError) {
        fprintf(stderr, "Error stopping audio stream: %s\n", Pa_GetErrorText(err));
        Pa_CloseStream(stream);
        Pa_Terminate();
        return 1;
    }

    // Close the audio stream.
    err = Pa_CloseStream(stream);
    if (err != paNoError) {
        fprintf(stderr, "Error closing audio stream: %s\n", Pa_GetErrorText(err));
        Pa_Terminate();
        return 1;
    }

    // Terminate PortAudio.
    Pa_Terminate();

    return 0;
}