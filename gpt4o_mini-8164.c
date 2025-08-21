//GPT-4o-mini DATASET v1.0 Category: Audio processing ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <portaudio.h>

#define SAMPLE_RATE 44100
#define FRAMES_PER_BUFFER 256
#define PI 3.141592654
#define MAX_VOLUME 0.5  // Max volume for the output

typedef struct {
    float frequency;  // Frequency of the sine wave
    float phase;      // Current phase of the wave
    float volume;     // Volume of the wave
} AudioData;

static int audioCallback(const void *inputBuffer, 
                         void *outputBuffer, 
                         unsigned long framesPerBuffer, 
                         const PaStreamCallbackTimeInfo *timeInfo,
                         PaStreamCallbackFlags statusFlags,
                         void *userData) {
    AudioData *data = (AudioData *)userData;
    float *out = (float *)outputBuffer;
    unsigned int i;

    for (i = 0; i < framesPerBuffer; i++) {
        // Generate sine wave
        float sample = data->volume * sinf(data->phase);
        *out++ = sample;  // Left channel
        *out++ = sample;  // Right channel
        data->phase += (2.0f * PI * data->frequency) / SAMPLE_RATE;

        // Wrap around the phase
        if (data->phase >= 2.0f * PI) {
            data->phase -= 2.0f * PI;
        }
    }
    
    return paContinue;
}

void playSineWave(float frequency, float volume) {
    AudioData data;
    data.frequency = frequency;
    data.phase = 0.0f;
    data.volume = volume;

    PaError err;
    err = Pa_Initialize();
    if (err != paNoError) {
        fprintf(stderr, "PortAudio error: %s\n", Pa_GetErrorText(err));
        return;
    }

    PaStream *stream;
    err = Pa_OpenDefaultStream(&stream,
                               0,          // No input
                               2,          // Stereo output
                               paFloat32,  // 32-bit floating point output
                               SAMPLE_RATE,
                               FRAMES_PER_BUFFER,
                               audioCallback,
                               &data);
    
    if (err != paNoError) {
        fprintf(stderr, "PortAudio error: %s\n", Pa_GetErrorText(err));
        return;
    }

    err = Pa_StartStream(stream);
    if (err != paNoError) {
        fprintf(stderr, "PortAudio error: %s\n", Pa_GetErrorText(err));
        return;
    }

    printf("Press Enter to stop playback...\n");
    getchar(); // Wait for user input

    err = Pa_StopStream(stream);
    if (err != paNoError) {
        fprintf(stderr, "PortAudio error: %s\n", Pa_GetErrorText(err));
    }

    err = Pa_CloseStream(stream);
    if (err != paNoError) {
        fprintf(stderr, "PortAudio error: %s\n", Pa_GetErrorText(err));
    }

    Pa_Terminate();
}

int main(int argc, char *argv[]) {
    if (argc < 3) {
        fprintf(stderr, "Usage: %s <frequency (Hz)> <volume (0.0-0.5)>\n", argv[0]);
        return 1;
    }

    float frequency = atof(argv[1]);
    float volume = atof(argv[2]);

    if (volume < 0.0f || volume > MAX_VOLUME) {
        fprintf(stderr, "Volume must be between 0.0 and %f\n", MAX_VOLUME);
        return 1;
    }

    printf("Playing a sine wave at %.2f Hz with volume %.2f...\n", frequency, volume);
    playSineWave(frequency, volume);

    return 0;
}