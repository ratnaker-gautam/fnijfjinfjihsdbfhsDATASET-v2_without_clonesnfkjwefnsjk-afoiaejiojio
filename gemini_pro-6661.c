//GEMINI-pro DATASET v1.0 Category: Audio processing ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <portaudio.h>
#include <string.h>

typedef struct {
    float frequency;
    float amplitude;
} Note;

typedef struct {
    int num_notes;
    Note notes[100];
} Melody;

Melody melody;

PaStream *stream;
PaError err;

int main() {
    melody.num_notes = 0;

    // Let's add a few notes to our melody
    Note note1 = {440.0f, 0.5f};
    add_note(&melody, note1);

    Note note2 = {660.0f, 0.3f};
    add_note(&melody, note2);

    Note note3 = {880.0f, 0.2f};
    add_note(&melody, note3);

    // Initialize PortAudio
    PaStreamParameters outputParameters;
    outputParameters.device = Pa_GetDefaultOutputDevice();
    if (outputParameters.device == paNoDevice) {
        fprintf(stderr, "Error: No output device found.\n");
        return -1;
    }
    outputParameters.channelCount = 1;
    outputParameters.sampleFormat = paFloat32;
    outputParameters.suggestedLatency = Pa_GetDeviceInfo(outputParameters.device)->defaultLowOutputLatency;
    outputParameters.hostApiSpecificStreamInfo = NULL;

    err = Pa_OpenStream(&stream, NULL, &outputParameters, 44100, 512, paClipOff, NULL, NULL);
    if (err != paNoError) {
        fprintf(stderr, "Error: %s\n", Pa_GetErrorText(err));
        return -1;
    }

    // Start the stream
    err = Pa_StartStream(stream);
    if (err != paNoError) {
        fprintf(stderr, "Error: %s\n", Pa_GetErrorText(err));
        return -1;
    }

    // Play our melody for 10 seconds
    float time = 0.0f;
    while (time < 10.0f) {
        float buffer[512];
        memset(buffer, 0, sizeof(buffer));

        // Fill the buffer with our melody
        for (int i = 0; i < 512; i++) {
            float sample = 0.0f;
            for (int j = 0; j < melody.num_notes; j++) {
                sample += melody.notes[j].amplitude * sinf(2.0f * M_PI * melody.notes[j].frequency * time);
            }
            buffer[i] = sample;
        }

        // Write the buffer to the stream
        err = Pa_WriteStream(stream, buffer, 512);
        if (err != paNoError) {
            fprintf(stderr, "Error: %s\n", Pa_GetErrorText(err));
            return -1;
        }

        time += 512.0f / 44100.0f;
    }

    // Stop the stream
    err = Pa_StopStream(stream);
    if (err != paNoError) {
        fprintf(stderr, "Error: %s\n", Pa_GetErrorText(err));
        return -1;
    }

    // Close the stream
    err = Pa_CloseStream(stream);
    if (err != paNoError) {
        fprintf(stderr, "Error: %s\n", Pa_GetErrorText(err));
        return -1;
    }

    return 0;
}

void add_note(Melody *melody, Note note) {
    melody->notes[melody->num_notes] = note;
    melody->num_notes++;
}