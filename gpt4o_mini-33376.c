//GPT-4o-mini DATASET v1.0 Category: Audio processing ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <portaudio.h>

#define SAMPLE_RATE    (44100)
#define FRAMES_PER_BUFFER (256)
#define NUM_SECONDS    (5)
#define SAMPLE_FORMAT  paFloat32
#define NUM_CHANNELS   (1) // Mono audio
#define PA_SAMPLE_TYPE  float

typedef struct {
    float gain;
    FILE *outputFile;
} AudioData;

static int audioCallback(const void *inputBuffer, void *outputBuffer,
                         unsigned long framesPerBuffer,
                         const PaStreamCallbackTimeInfo *timeInfo,
                         PaStreamCallbackFlags statusFlags,
                         void *userData) {
    AudioData *data = (AudioData *)userData;
    const float *in = (const float *)inputBuffer;
    float *out = (float *)outputBuffer;

    for (unsigned long i = 0; i < framesPerBuffer; i++) {
        // Apply gain
        *out++ = (*in++) * data->gain;  // Write modified sample to output
    }

    fwrite(outputBuffer, sizeof(float), framesPerBuffer, data->outputFile); // Write to file
    return paContinue;
}

void cleanUp(FILE *file) {
    if (file) {
        fclose(file);
    }
}

int main(int argc, char *argv[]) {
    AudioData data;
    data.gain = 2.0f; // Increase the audio amplitude by 2x
    data.outputFile = fopen("output.wav", "wb");

    if (!data.outputFile) {
        fprintf(stderr, "Could not open output file.\n");
        return 1;
    }

    // Write a simple WAV header
    fprintf(data.outputFile, "RIFF");
    fwrite(&(data.gain), sizeof(float), 1, data.outputFile); // Placeholder for data size
    fprintf(data.outputFile, "WAVEfmt "); 
    unsigned int fmtChunkSize = 16;
    fwrite(&fmtChunkSize, sizeof(unsigned int), 1, data.outputFile);
    unsigned short audioFormat = 3; // Floating point
    fwrite(&audioFormat, sizeof(unsigned short), 1, data.outputFile);
    unsigned short numChannels = NUM_CHANNELS;
    fwrite(&numChannels, sizeof(unsigned short), 1, data.outputFile);
    unsigned int sampleRate = SAMPLE_RATE;
    fwrite(&sampleRate, sizeof(unsigned int), 1, data.outputFile);
    unsigned int byteRate = SAMPLE_RATE * NUM_CHANNELS * sizeof(PA_SAMPLE_TYPE);
    fwrite(&byteRate, sizeof(unsigned int), 1, data.outputFile);
    unsigned short blockAlign = NUM_CHANNELS * sizeof(PA_SAMPLE_TYPE);
    fwrite(&blockAlign, sizeof(unsigned short), 1, data.outputFile);
    unsigned short bitsPerSample = sizeof(PA_SAMPLE_TYPE) * 8;
    fwrite(&bitsPerSample, sizeof(unsigned short), 1, data.outputFile);
    fprintf(data.outputFile, "data");

    // Setup PortAudio
    PaError err;
    err = Pa_Initialize();
    if (err != paNoError) {
        fprintf(stderr, "PortAudio error: %s\n", Pa_GetErrorText(err));
        cleanUp(data.outputFile);
        return 1;
    }

    PaStream *stream;
    err = Pa_OpenDefaultStream(&stream,
                               NUM_CHANNELS,          // Input channels
                               NUM_CHANNELS,          // Output channels
                               SAMPLE_FORMAT,         // Sample format
                               SAMPLE_RATE,           // Sample rate
                               FRAMES_PER_BUFFER,     // Frames per buffer
                               audioCallback,         // Your callback function
                               &data);                // User data

    if (err != paNoError) {
        fprintf(stderr, "PortAudio error: %s\n", Pa_GetErrorText(err));
        cleanUp(data.outputFile);
        return 1;
    }

    err = Pa_StartStream(stream);
    if (err != paNoError) {
        fprintf(stderr, "PortAudio error: %s\n", Pa_GetErrorText(err));
        cleanUp(data.outputFile);
        return 1;
    }
    
    printf("Recording and processing audio...\n");
    Pa_Sleep(NUM_SECONDS * 1000); // Sleep for the duration of the recording

    err = Pa_StopStream(stream);
    if (err != paNoError) {
        fprintf(stderr, "PortAudio error: %s\n", Pa_GetErrorText(err));
    }

    err = Pa_CloseStream(stream);
    if (err != paNoError) {
        fprintf(stderr, "PortAudio error: %s\n", Pa_GetErrorText(err));
    }

    Pa_Terminate();

    // Finalize the WAV file header
    fseek(data.outputFile, 4, SEEK_SET);
    unsigned int totalSize = (NUM_SECONDS * SAMPLE_RATE * sizeof(PA_SAMPLE_TYPE)) + 36;
    fwrite(&totalSize, sizeof(unsigned int), 1, data.outputFile);
    fseek(data.outputFile, 40, SEEK_SET);
    unsigned int dataSize = NUM_SECONDS * SAMPLE_RATE * sizeof(PA_SAMPLE_TYPE);
    fwrite(&dataSize, sizeof(unsigned int), 1, data.outputFile);

    cleanUp(data.outputFile);
    printf("Audio processing complete! Output saved to 'output.wav'.\n");
    return 0;
}