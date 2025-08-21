//GEMINI-pro DATASET v1.0 Category: Audio processing ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <portaudio.h>

#define NUM_CHANNELS 2
#define SAMPLE_RATE 44100
#define FRAMES_PER_BUFFER 512

typedef struct {
    float left_gain;
    float right_gain;
} ChannelGains;

static int callback(const void *input_buffer, void *output_buffer,
                    unsigned long frames_per_buffer,
                    const PaStreamCallbackTimeInfo* time_info,
                    PaStreamCallbackFlags status_flags,
                    void *user_data)
{
    float *in = (float *)input_buffer;
    float *out = (float *)output_buffer;
    ChannelGains *gains = (ChannelGains *)user_data;

    for (unsigned int i = 0; i < frames_per_buffer; i++) {
        out[2 * i] = in[2 * i] * gains->left_gain;
        out[2 * i + 1] = in[2 * i + 1] * gains->right_gain;
    }

    return paContinue;
}

int main(int argc, char *argv[])
{
    PaStream *stream;
    PaError err;
    ChannelGains gains;

    if (argc != 3) {
        fprintf(stderr, "Usage: %s <left_gain> <right_gain>\n", argv[0]);
        return EXIT_FAILURE;
    }

    gains.left_gain = atof(argv[1]);
    gains.right_gain = atof(argv[2]);

    err = Pa_Initialize();
    if (err != paNoError) {
        fprintf(stderr, "PortAudio error: %s\n", Pa_GetErrorText(err));
        return EXIT_FAILURE;
    }

    err = Pa_OpenDefaultStream(&stream,
                               NUM_CHANNELS,
                               NUM_CHANNELS,
                               paFloat32,
                               SAMPLE_RATE,
                               FRAMES_PER_BUFFER,
                               callback,
                               &gains);
    if (err != paNoError) {
        fprintf(stderr, "PortAudio error: %s\n", Pa_GetErrorText(err));
        Pa_Terminate();
        return EXIT_FAILURE;
    }

    err = Pa_StartStream(stream);
    if (err != paNoError) {
        fprintf(stderr, "PortAudio error: %s\n", Pa_GetErrorText(err));
        Pa_Terminate();
        return EXIT_FAILURE;
    }

    printf("Press ENTER to quit.\n");
    getchar();

    err = Pa_StopStream(stream);
    if (err != paNoError) {
        fprintf(stderr, "PortAudio error: %s\n", Pa_GetErrorText(err));
        Pa_Terminate();
        return EXIT_FAILURE;
    }

    err = Pa_CloseStream(stream);
    if (err != paNoError) {
        fprintf(stderr, "PortAudio error: %s\n", Pa_GetErrorText(err));
        Pa_Terminate();
        return EXIT_FAILURE;
    }

    Pa_Terminate();
    return EXIT_SUCCESS;
}