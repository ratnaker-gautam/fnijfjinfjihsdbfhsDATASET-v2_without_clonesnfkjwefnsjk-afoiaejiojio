//GEMINI-pro DATASET v1.0 Category: Audio processing ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <portaudio.h>

#define NUM_SECONDS   (5)
#define SAMPLE_RATE   (44100)
#define NUM_CHANNELS  (2)
#define FRAMES_PER_BUFFER  (64)

typedef struct {
    float left_phase;
    float right_phase;
} paTestData;

static int paCallback(const void *inputBuffer, void *outputBuffer,
                       unsigned long framesPerBuffer,
                       const PaStreamCallbackTimeInfo* timeInfo,
                       PaStreamCallbackFlags statusFlags,
                       void *userData)
{
    paTestData *data = (paTestData*)userData;
    float *out = (float*)outputBuffer;

    (void) inputBuffer; /* Prevent unused variable warning. */

    for(unsigned int i = 0; i < framesPerBuffer; i++) {
        *out++ = data->left_phase;  /* left */
        *out++ = data->right_phase; /* right */

        /* Update the phase by adding the current frequency multiplied by the time
           increment.  This is effectively the formula: phase += (freq * time). */
        data->left_phase += 440.0f * (1.0f / SAMPLE_RATE);
        data->right_phase += 880.0f * (1.0f / SAMPLE_RATE);

        /* Wrap the phase back to within the valid range. */
        if( data->left_phase > 1.0f ) data->left_phase -= 1.0f;
        if( data->right_phase > 1.0f ) data->right_phase -= 1.0f;
    }

    return 0;
}

int main(void) {
    PaStream *stream;
    PaError err;
    paTestData data;

    printf("PortAudio Test: output sine waves.\n");

    /* Initialize data. */
    data.left_phase = 0.0;
    data.right_phase = 0.0;

    /* Open an audio I/O stream. */
    err = Pa_OpenDefaultStream(&stream,
                               0,          /* no input channels */
                               NUM_CHANNELS,     /* stereo output */
                               paFloat32,      /* 32 bit floating point output */
                               SAMPLE_RATE,
                               FRAMES_PER_BUFFER,
                               paCallback,
                               &data);

    if( err != paNoError ) goto error;

    /* Now just sit back and let the callback function do all the work. */
    err = Pa_StartStream(stream);
    if( err != paNoError ) goto error;

    /* Sleep for several seconds. */
    Pa_Sleep(NUM_SECONDS * 1000);

    /* Stop the stream. */
    err = Pa_StopStream(stream);
    if( err != paNoError ) goto error;

    /* Close the stream. */
    err = Pa_CloseStream(stream);
    if( err != paNoError ) goto error;

    printf("Test finished.\n");
    return 0;

error:
    Pa_Terminate();
    fprintf(stderr, "An error occurred while using the portaudio stream\n");
    fprintf(stderr, "Error number: %d\n", err);
    fprintf(stderr, "Error message: %s\n", Pa_GetErrorText(err));
    return err;
}