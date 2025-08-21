//GEMINI-pro DATASET v1.0 Category: Audio processing ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <portaudio.h>

#define SR 44100
#define BLKSZ 1024

static int16_t in[BLKSZ], out[BLKSZ];

static int process(const void *input, void *output, unsigned long frameCount, const PaStreamCallbackTimeInfo *timeInfo, PaStreamCallbackFlags statusFlags, void *data)
{
    const float *inF = (const float *)input;
    float *outF = (float *)output;
    for (int i = 0; i < frameCount; i++) {
        outF[i] = inF[i] * 0.5;
    }
    return 0;
}

int main()
{
    fprintf(stdout, "\n%*s\n", 100, " _,-'""`-._ ");
    fprintf(stdout, "\n%*s\n", 90, "_/_/_/_/_/_/_\\");
    fprintf(stdout, "\n%*s\n\n", 80, "|\u2665|\u2665|\u2665|\u2665|\u2665|\u2665|\u2665|\u2665|\u2665|\u2665|\u2665|");
    fprintf(stdout, "*%*s\n\n", 79, "0 x x . . . . . . . . . . . . . . . . . . . . . . . . . . x x 0");
    fprintf(stdout, "*%*s\n", 79, "- - .-  .-.  -  .-.  -  .-.  -  .-.  -  .-.  -  .- -. -");
    fprintf(stdout, "*%*s\n", 79, "|> 0Ox0 0#0 0#0 0#0 0#0 0#0 0#0 0#0 0#0 0#0 0Ox0 <|");
    fprintf(stdout, "*%*s\n", 79, "- - '`-  `-`  `-  `-`  `-  `-`  `-  `-`  `-  `-`  `-");
    fprintf(stdout, "*%*s\n", 79, "0 x x . . . . . . . . . . . . . . . . . . . . . . . . . x x 0");
    fprintf(stdout, "\n%*s\n\n", 80, "|_|_|_|_|_|_|_/");
    fprintf(stdout, "%*s\n\n\n", 95, "    A p s y c h e d e l i c A u d i o P r o c e s s o r");

    PaStream *stream;
    PaStreamParameters inParameters, outParameters;
    PaError err;

    // Define the audio parameters
    inParameters.device = Pa_GetDefaultInputDevice();
    if (inParameters.device == paNoDevice) {
        fprintf(stderr, "Error: No input device found.\n");
        return -1;
    }
    outParameters.device = Pa_GetDefaultOutputDevice();
    if (outParameters.device == paNoDevice) {
        fprintf(stderr, "Error: No output device found.\n");
        return -1;
    }
    inParameters.channelCount = 1;
    outParameters.channelCount = 1;
    inParameters.sampleFormat = paFloat32;
    outParameters.sampleFormat = paFloat32;
    inParameters.suggestedLatency = Pa_GetDeviceInfo(inParameters.device)->defaultLowInputLatency;
    outParameters.suggestedLatency = Pa_GetDeviceInfo(outParameters.device)->defaultLowOutputLatency;
    inParameters.hostApiSpecificStreamInfo = NULL;
    outParameters.hostApiSpecificStreamInfo = NULL;

    // Open the audio stream
    err = Pa_OpenStream(&stream, &inParameters, &outParameters, SR, BLKSZ, paNoFlag, process, NULL);
    if (err != paNoError) {
        fprintf(stderr, "Error: Pa_OpenStream() failed: %s\n", Pa_GetErrorText(err));
        return -1;
    }

    // Start the audio stream
    err = Pa_StartStream(stream);
    if (err != paNoError) {
        fprintf(stderr, "Error: Pa_StartStream() failed: %s\n", Pa_GetErrorText(err));
        return -1;
    }

    // Wait for the audio stream to finish
    fprintf(stdout, "Press any key to stop...\n");
    getchar();

    // Stop the audio stream
    err = Pa_StopStream(stream);
    if (err != paNoError) {
        fprintf(stderr, "Error: Pa_StopStream() failed: %s\n", Pa_GetErrorText(err));
        return -1;
    }

    // Close the audio stream
    err = Pa_CloseStream(stream);
    if (err != paNoError) {
        fprintf(stderr, "Error: Pa_CloseStream() failed: %s\n", Pa_GetErrorText(err));
        return -1;
    }

    fprintf(stdout, "Goodbye!\n");

    return 0;
}