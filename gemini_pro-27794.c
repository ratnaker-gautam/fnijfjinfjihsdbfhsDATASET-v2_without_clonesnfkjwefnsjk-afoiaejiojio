//GEMINI-pro DATASET v1.0 Category: Audio processing ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <portaudio.h>
#include <math.h>

// Callback function for PortAudio
int paCallback(const void *inputBuffer, void *outputBuffer,
               unsigned long framesPerBuffer,
               const PaStreamCallbackTimeInfo* timeInfo,
               PaStreamCallbackFlags statusFlags,
               void *userData)
{
    float *in = (float *)inputBuffer;
    float *out = (float *)outputBuffer;
    unsigned int i;
    (void) timeInfo; /* Prevent unused variable warning. */
    (void) statusFlags; /* Prevent unused variable warning. */
    (void) userData; /* Prevent unused variable warning. */

    for (i = 0; i < framesPerBuffer; i++)
    {
        // Do something with the input data in `in`
        // ...

        // Do something with the output data in `out`
        // ...
    }

    return paContinue;
}

// Main function
int main(void)
{
    // Initialize PortAudio
    PaError err = Pa_Initialize();
    if (err != paNoError)
    {
        fprintf(stderr, "PortAudio error: %s\n", Pa_GetErrorText(err));
        return 1;
    }

    // Open an audio stream
    PaStream *stream;
    err = Pa_OpenDefaultStream(&stream, 1, 1, paFloat32, 44100, 512, paCallback, NULL);
    if (err != paNoError)
    {
        fprintf(stderr, "PortAudio error: %s\n", Pa_GetErrorText(err));
        Pa_Terminate();
        return 1;
    }

    // Start the stream
    err = Pa_StartStream(stream);
    if (err != paNoError)
    {
        fprintf(stderr, "PortAudio error: %s\n", Pa_GetErrorText(err));
        Pa_CloseStream(stream);
        Pa_Terminate();
        return 1;
    }

    // Keep the program running until the user presses 'q'
    printf("Press 'q' to quit.\n");
    while (1)
    {
        if (getchar() == 'q')
        {
            break;
        }
    }

    // Stop the stream
    err = Pa_StopStream(stream);
    if (err != paNoError)
    {
        fprintf(stderr, "PortAudio error: %s\n", Pa_GetErrorText(err));
        Pa_CloseStream(stream);
        Pa_Terminate();
        return 1;
    }

    // Close the stream
    err = Pa_CloseStream(stream);
    if (err != paNoError)
    {
        fprintf(stderr, "PortAudio error: %s\n", Pa_GetErrorText(err));
        Pa_Terminate();
        return 1;
    }

    // Terminate PortAudio
    Pa_Terminate();

    return 0;
}