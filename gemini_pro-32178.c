//GEMINI-pro DATASET v1.0 Category: Audio processing ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <portaudio.h>

#define NUM_CHANNELS 2
#define SAMPLE_RATE 44100
#define FRAMES_PER_BUFFER 512

static int recordCallback(const void *inputBuffer, void *outputBuffer, unsigned long framesPerBuffer, const PaStreamCallbackTimeInfo* timeInfo, PaStreamCallbackFlags statusFlags, void *userData)
{
    /* Cast the data passed through the user data pointer to the correct type. */
    float *recordedSamples = (float*)userData;

    /* Copy the recorded samples into the output buffer. */
    memcpy(outputBuffer, inputBuffer, framesPerBuffer * NUM_CHANNELS * sizeof(float));

    /* Return 0 to indicate that the callback was successful. */
    return 0;
}

int main(void)
{
    /* Initialize PortAudio. */
    PaError err = Pa_Initialize();
    if (err != paNoError) {
        fprintf(stderr, "Error initializing PortAudio: %s\n", Pa_GetErrorText(err));
        return -1;
    }

    /* Open an audio input stream. */
    PaStream *stream;
    err = Pa_OpenStream(&stream, NUM_CHANNELS, 0, paFloat32, SAMPLE_RATE, FRAMES_PER_BUFFER, recordCallback, NULL);
    if (err != paNoError) {
        fprintf(stderr, "Error opening audio input stream: %s\n", Pa_GetErrorText(err));
        return -1;
    }

    /* Start the audio input stream. */
    err = Pa_StartStream(stream);
    if (err != paNoError) {
        fprintf(stderr, "Error starting audio input stream: %s\n", Pa_GetErrorText(err));
        return -1;
    }

    /* Record for 5 seconds. */
    Pa_Sleep(5 * 1000);

    /* Stop the audio input stream. */
    err = Pa_StopStream(stream);
    if (err != paNoError) {
        fprintf(stderr, "Error stopping audio input stream: %s\n", Pa_GetErrorText(err));
        return -1;
    }

    /* Close the audio input stream. */
    err = Pa_CloseStream(stream);
    if (err != paNoError) {
        fprintf(stderr, "Error closing audio input stream: %s\n", Pa_GetErrorText(err));
        return -1;
    }

    /* Terminate PortAudio. */
    err = Pa_Terminate();
    if (err != paNoError) {
        fprintf(stderr, "Error terminating PortAudio: %s\n", Pa_GetErrorText(err));
        return -1;
    }

    return 0;
}