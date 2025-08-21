//GPT-4o-mini DATASET v1.0 Category: Audio processing ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <sndfile.h>
#include <portaudio.h>

#define FRAMES_PER_BUFFER (256)
#define SAMPLE_RATE (44100)

typedef struct {
    SF_INFO sfinfo;
    SNDFILE *sndfile;
    float gain;
    float *buffer;
    int bufferSize;
    int readCount;
} AudioData;

static int audioCallback(const void *inputBuffer, 
                         void *outputBuffer, 
                         unsigned long framesPerBuffer, 
                         const PaStreamCallbackTimeInfo *timeInfo, 
                         PaStreamCallbackFlags statusFlags, 
                         void *userData) {
    AudioData *audioData = (AudioData *)userData;
    float *out = (float *)outputBuffer;
    sf_count_t readCount;

    // Read audio data from file
    readCount = sf_readf_float(audioData->sndfile, audioData->buffer, framesPerBuffer);
    if (readCount < 0) {
        fprintf(stderr, "Error reading audio file\n");
        return paComplete;
    }

    // Apply gain
    for (int i = 0; i < readCount; i++) {
        out[i] = audioData->buffer[i] * audioData->gain;
    }

    // If we reached the end, return paComplete
    if (readCount < framesPerBuffer) {
        return paComplete;
    }

    return paContinue;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <audio_file.wav>\n", argv[0]);
        return EXIT_FAILURE;
    }

    AudioData audioData = {0};

    // Open audio file
    audioData.sndfile = sf_open(argv[1], SFM_READ, &audioData.sfinfo);
    if (!audioData.sndfile) {
        fprintf(stderr, "Could not open file \"%s\": %s\n", argv[1], sf_strerror(NULL));
        return EXIT_FAILURE;
    }

    // Allocate buffer for audio data
    audioData.bufferSize = FRAMES_PER_BUFFER;
    audioData.buffer = (float *)malloc(audioData.bufferSize * sizeof(float));
    if (!audioData.buffer) {
        fprintf(stderr, "Could not allocate buffer\n");
        sf_close(audioData.sndfile);
        return EXIT_FAILURE;
    }

    audioData.gain = 0.5f; // Set gain factor

    // Initialize PortAudio
    PaError err = Pa_Initialize();
    if (err != paNoError) {
        fprintf(stderr, "PortAudio error: %s\n", Pa_GetErrorText(err));
        free(audioData.buffer);
        sf_close(audioData.sndfile);
        return EXIT_FAILURE;
    }

    // Open an audio stream
    PaStream *stream;
    err = Pa_OpenStream(&stream,
                        NULL, // No input
                        &(PaStreamParameters){ .device = Pa_GetDefaultOutputDevice(), 
                                                .channelCount = audioData.sfinfo.channels, 
                                                .sampleFormat = paFloat32, 
                                                .suggestedLatency = Pa_GetDeviceInfo(Pa_GetDefaultOutputDevice())->defaultLowInputLatency,
                                                .hostApiSpecificStreamInfo = NULL },
                        SAMPLE_RATE,
                        FRAMES_PER_BUFFER,
                        paClipOff, // We won't output out of range samples so don't bother clipping 
                        audioCallback,
                        &audioData);

    if (err != paNoError) {
        fprintf(stderr, "PortAudio error: %s\n", Pa_GetErrorText(err));
        free(audioData.buffer);
        sf_close(audioData.sndfile);
        return EXIT_FAILURE;
    }

    // Start the audio stream
    err = Pa_StartStream(stream);
    if (err != paNoError) {
        fprintf(stderr, "PortAudio error: %s\n", Pa_GetErrorText(err));
        free(audioData.buffer);
        sf_close(audioData.sndfile);
        return EXIT_FAILURE;
    }

    // Wait until audio playback is finished
    while (Pa_IsStreamActive(stream)) {
        Pa_Sleep(100);
    }

    // Cleanup
    Pa_StopStream(stream);
    Pa_CloseStream(stream);
    Pa_Terminate();
    free(audioData.buffer);
    sf_close(audioData.sndfile);

    return EXIT_SUCCESS;
}