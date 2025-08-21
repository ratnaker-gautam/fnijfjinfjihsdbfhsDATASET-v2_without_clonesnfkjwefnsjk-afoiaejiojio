//GEMINI-pro DATASET v1.0 Category: Audio processing ; Style: authentic
#include <stdlib.h>
#include <stdio.h>
#include <portaudio.h>

#define SAMPLE_RATE (44100)
#define FRAMES_PER_BUFFER (512)
#define NUM_CHANNELS (2)

static int callback(const void *inputBuffer, void *outputBuffer,
                   unsigned long framesPerBuffer,
                   const PaStreamCallbackTimeInfo* timeInfo,
                   PaStreamCallbackFlags statusFlags,
                   void *userData)
{
    (void)inputBuffer; /* Prevent unused variable warning. */
    float *out = (float*)outputBuffer;
    unsigned int i;
    (void)timeInfo; /* Prevent unused variable warning. */
    (void)statusFlags; /* Prevent unused variable warning. */
    (void)userData; /* Prevent unused variable warning. */

    for (i = 0; i < framesPerBuffer; i++) {
        *out++ = rand() / (RAND_MAX + 1.0);  /* Left channel */
        *out++ = rand() / (RAND_MAX + 1.0);  /* Right channel */
    }

    return 0;
}

int main(void)
{
    PaStream *stream;
    PaError err;

    err = Pa_Initialize();
    if (err != paNoError) {
        fprintf(stderr, "PortAudio error: %s\n", Pa_GetErrorText(err));
        return -1;
    }

    err = Pa_OpenDefaultStream(&stream,
                              0,          /* No input channels */
                              NUM_CHANNELS,      /* Stereo output */
                              paFloat32,      /* 32-bit floating point output */
                              SAMPLE_RATE,
                              FRAMES_PER_BUFFER,
                              callback,    /* Sample generation callback */
                              NULL);       /* No user data passed to callback */
    if (err != paNoError) {
        fprintf(stderr, "PortAudio error: %s\n", Pa_GetErrorText(err));
        return -1;
    }

    err = Pa_StartStream(stream);
    if (err != paNoError) {
        fprintf(stderr, "PortAudio error: %s\n", Pa_GetErrorText(err));
        return -1;
    }

    getchar();  /* Keep the program running and the sound playing until
                 the user presses a key. */

    err = Pa_StopStream(stream);
    if (err != paNoError) {
        fprintf(stderr, "PortAudio error: %s\n", Pa_GetErrorText(err));
        return -1;
    }

    err = Pa_CloseStream(stream);
    if (err != paNoError) {
        fprintf(stderr, "PortAudio error: %s\n", Pa_GetErrorText(err));
        return -1;
    }

    Pa_Terminate();

    return 0;
}