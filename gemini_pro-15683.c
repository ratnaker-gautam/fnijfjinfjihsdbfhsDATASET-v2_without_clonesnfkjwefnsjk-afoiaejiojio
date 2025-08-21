//GEMINI-pro DATASET v1.0 Category: Audio processing ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <portaudio.h>
#include <math.h>

#define NUM_CHANNELS  2
#define SAMPLE_RATE   44100
#define FRAMES_PER_BUFFER    512

typedef struct {
    float *buffer;
    int bufferSize;
    int bufferIndex;
} Buffer;

Buffer buffer;

void initBuffer(Buffer *buffer, int bufferSize) {
    buffer->buffer = malloc(sizeof(float) * bufferSize);
    buffer->bufferSize = bufferSize;
    buffer->bufferIndex = 0;
}

void processAudio(float *input, float *output, unsigned long frameCount, const PaStreamCallbackTimeInfo* timeInfo, PaStreamCallbackFlags statusFlags) {
    
    for (int i = 0; i < frameCount; i++) {
 
        // Write input to buffer
        buffer.buffer[buffer.bufferIndex++] = input[i];

        // If buffer is full, process it
        if (buffer.bufferIndex >= buffer.bufferSize) {
            
            // Apply effects to buffer data

            // Delay effect
            for (int j = 0; j < buffer.bufferSize - 1; j++) {
                buffer.buffer[j] = buffer.buffer[j] + 0.5 * buffer.buffer[j + 1];
            }
            
            // Reverb effect
            for (int j = 0; j < buffer.bufferSize; j++) {
                buffer.buffer[j] = buffer.buffer[j] + 0.25 * buffer.buffer[j - 10];
            }
            
            // Write processed buffer to output
            for (int j = 0; j < frameCount; j++) {
                output[i] = buffer.buffer[buffer.bufferIndex++];
            }
        }
    }
}

int main() {

    PaStream *stream;
    PaError err;

    initBuffer(&buffer, FRAMES_PER_BUFFER);

    // Initialize PortAudio
    err = Pa_Initialize();
    if (err != paNoError) goto error;

    // Open audio stream
    err = Pa_OpenDefaultStream(&stream, NUM_CHANNELS, NUM_CHANNELS, paFloat32, SAMPLE_RATE, FRAMES_PER_BUFFER, processAudio, NULL);
    if (err != paNoError) goto error;

    // Start audio stream
    err = Pa_StartStream(stream);
    if (err != paNoError) goto error;

    // Wait for user to press 'q' to quit
    while (getchar() != 'q') {}

    // Stop audio stream
    err = Pa_StopStream(stream);
    if (err != paNoError) goto error;

    // Close audio stream
    err = Pa_CloseStream(stream);
    if (err != paNoError) goto error;

    // Terminate PortAudio
    Pa_Terminate();

    free(buffer.buffer);
    return 0;

error:
    Pa_Terminate();
    free(buffer.buffer);
    fprintf(stderr, "An error occured: %s\n", Pa_GetErrorText(err));
    return err;
}