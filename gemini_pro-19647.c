//GEMINI-pro DATASET v1.0 Category: Audio processing ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <portaudio.h>

// Define the sample rate and number of channels.
#define SAMPLE_RATE 44100
#define NUM_CHANNELS 2

// Define the block size.
#define BLOCK_SIZE 1024

// Define the number of seconds to record.
#define SECONDS_TO_RECORD 10

// Define the callback function.
static int recordCallback(const void *inputBuffer, void *outputBuffer,
                         unsigned long framesPerBuffer,
                         const PaStreamCallbackTimeInfo* timeInfo,
                         PaStreamCallbackFlags statusFlags,
                         void *userData)
{
    // Cast the user data to a pointer to a FILE.
    FILE *file = (FILE *)userData;

    // Write the input buffer to the file.
    fwrite(inputBuffer, sizeof(short), framesPerBuffer * NUM_CHANNELS, file);

    // Return paContinue.
    return paContinue;
}

int main(void)
{
    // Initialize PortAudio.
    PaError err = Pa_Initialize();
    if (err != paNoError) {
        fprintf(stderr, "Error initializing PortAudio: %s\n", Pa_GetErrorText(err));
        return EXIT_FAILURE;
    }

    // Open a file to write the recorded data to.
    FILE *file = fopen("recording.raw", "wb");
    if (file == NULL) {
        fprintf(stderr, "Error opening file for writing.\n");
        Pa_Terminate();
        return EXIT_FAILURE;
    }

    // Open the default input device.
    PaStream *stream;
    err = Pa_OpenDefaultStream(&stream, NUM_CHANNELS, 0, paInt16, SAMPLE_RATE, BLOCK_SIZE, recordCallback, file);
    if (err != paNoError) {
        fprintf(stderr, "Error opening default input device: %s\n", Pa_GetErrorText(err));
        fclose(file);
        Pa_Terminate();
        return EXIT_FAILURE;
    }

    // Start the stream.
    err = Pa_StartStream(stream);
    if (err != paNoError) {
        fprintf(stderr, "Error starting stream: %s\n", Pa_GetErrorText(err));
        fclose(file);
        Pa_Terminate();
        return EXIT_FAILURE;
    }

    // Record for the specified number of seconds.
    Pa_Sleep(SECONDS_TO_RECORD * 1000);

    // Stop the stream.
    err = Pa_StopStream(stream);
    if (err != paNoError) {
        fprintf(stderr, "Error stopping stream: %s\n", Pa_GetErrorText(err));
        fclose(file);
        Pa_Terminate();
        return EXIT_FAILURE;
    }

    // Close the stream.
    err = Pa_CloseStream(stream);
    if (err != paNoError) {
        fprintf(stderr, "Error closing stream: %s\n", Pa_GetErrorText(err));
        fclose(file);
        Pa_Terminate();
        return EXIT_FAILURE;
    }

    // Close the file.
    fclose(file);

    // Terminate PortAudio.
    Pa_Terminate();

    return EXIT_SUCCESS;
}