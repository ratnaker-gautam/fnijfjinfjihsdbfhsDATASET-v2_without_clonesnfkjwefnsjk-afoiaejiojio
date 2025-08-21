//GPT-4o-mini DATASET v1.0 Category: Audio processing ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <portaudio.h>

#define SAMPLE_RATE 44100
#define FRAMES_PER_BUFFER  256
#define TWO_PI (3.14159265 * 2.0)

typedef struct
{
    float frequency;
    float phase;
} SineWaveData;

static int audioCallback(const void *inputBuffer, 
                         void *outputBuffer, 
                         unsigned long framesPerBuffer, 
                         const PaStreamCallbackTimeInfo *timeInfo, 
                         PaStreamCallbackFlags statusFlags,
                         void *userData)
{
    SineWaveData *data = (SineWaveData *)userData;
    float *out = (float *)outputBuffer;
    unsigned int i;
    
    for (i = 0; i < framesPerBuffer; i++)
    {
        // Generate the sample
        *out++ = (float)(0.5 * sin(data->phase));
        // Update the phase for next sample
        data->phase += data->frequency * TWO_PI / SAMPLE_RATE;
        if (data->phase >= TWO_PI)
            data->phase -= TWO_PI; 
    }
    
    return paContinue;
}

int main(void)
{
    PaError err;
    
    // Initialize PortAudio
    err = Pa_Initialize();
    if (err != paNoError) {
        printf("PortAudio Error: %s\n", Pa_GetErrorText(err));
        return -1;
    }

    SineWaveData sineWaveData;
    sineWaveData.frequency = 440.0; // A4 note
    sineWaveData.phase = 0.0;

    // Open the audio stream
    PaStream *stream;
    err = Pa_OpenDefaultStream(&stream,
                               0,          // no input channels
                               1,          // mono output
                               paFloat32,  // floating point output
                               SAMPLE_RATE,
                               FRAMES_PER_BUFFER,
                               audioCallback,
                               &sineWaveData);
    if (err != paNoError) {
        printf("PortAudio Error: %s\n", Pa_GetErrorText(err));
        return -1;
    }

    // Start the audio stream
    err = Pa_StartStream(stream);
    if (err != paNoError) {
        printf("PortAudio Error: %s\n", Pa_GetErrorText(err));
        return -1;
    }

    printf("Press Enter to stop the sound...\n");
    getchar(); // Wait for user input

    // Stop and close the audio stream
    err = Pa_StopStream(stream);
    if (err != paNoError) {
        printf("PortAudio Error: %s\n", Pa_GetErrorText(err));
        return -1;
    }

    err = Pa_CloseStream(stream);
    if (err != paNoError) {
        printf("PortAudio Error: %s\n", Pa_GetErrorText(err));
        return -1;
    }

    // Terminate PortAudio
    Pa_Terminate();
    printf("Thank you for playing with audio! Goodbye!\n");
    return 0;
}