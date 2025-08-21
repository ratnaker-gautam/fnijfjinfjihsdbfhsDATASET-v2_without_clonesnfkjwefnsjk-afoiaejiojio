//GPT-4o-mini DATASET v1.0 Category: Audio processing ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#pragma pack(1) // Ensure that struct packing is 1 byte

typedef struct {
    char riff[4];        // RIFF Header
    uint32_t overallSize; // File size - 8
    char wave[4];        // WAVE Header
    char fmt[4];         // FMT header
    uint32_t fmtSize;    // Size of fmt
    uint16_t audioFormat; // Audio format 1=PCM
    uint16_t numChannels; // Number of channels
    uint32_t sampleRate;  // Sampling Frequency in Hz
    uint32_t byteRate;     // bytes per second
    uint16_t blockAlign;   // 2=16-bit mono, 4=16-bit stereo
    uint16_t bitsPerSample; // Number of bits per sample (8/16)
    char data[4];         // DATA header
    uint32_t dataSize;    // Sample data size
} WavHeader;

void amplify_audio(const char *input_filename, const char *output_filename, float amplification_factor) {
    FILE *input_file = fopen(input_filename, "rb");
    if (!input_file) {
        perror("Could not open input file");
        return;
    }

    WavHeader header;
    fread(&header, sizeof(WavHeader), 1, input_file);
    
    if (strncmp(header.riff, "RIFF", 4) != 0 || strncmp(header.wave, "WAVE", 4) != 0) {
        fprintf(stderr, "Not a valid WAV file!\n");
        fclose(input_file);
        return;
    }

    printf("Processing WAV file:\n");
    printf("Channels: %d\n", header.numChannels);
    printf("Sample Rate: %d\n", header.sampleRate);
    printf("Bits Per Sample: %d\n", header.bitsPerSample);
    
    int16_t *buffer = (int16_t *)malloc(header.dataSize);
    if (!buffer) {
        perror("Could not allocate memory for audio data");
        fclose(input_file);
        return;
    }

    fread(buffer, sizeof(int16_t), header.dataSize / sizeof(int16_t), input_file);
    fclose(input_file);

    // Amplifying audio
    for (uint32_t i = 0; i < header.dataSize / sizeof(int16_t); i++) {
        int32_t sample = (int32_t)(buffer[i] * amplification_factor);
        // Clamp to the limits of int16_t
        if (sample > INT16_MAX) {
            buffer[i] = INT16_MAX;
        } else if (sample < INT16_MIN) {
            buffer[i] = INT16_MIN;
        } else {
            buffer[i] = (int16_t)sample;
        }
    }

    // Writing to output file
    FILE *output_file = fopen(output_filename, "wb");
    if (!output_file) {
        perror("Could not open output file");
        free(buffer);
        return;
    }

    fwrite(&header, sizeof(WavHeader), 1, output_file);
    fwrite(buffer, sizeof(int16_t), header.dataSize / sizeof(int16_t), output_file);

    printf("Amplification complete. Output saved to: %s\n", output_filename);
    fclose(output_file);
    free(buffer);
}

int main() {
    const char *input_filename = "input.wav";
    const char *output_filename = "output.wav";
    float amplification_factor = 2.0f; // Adjust amplification factor as needed

    amplify_audio(input_filename, output_filename, amplification_factor);
    return 0;
}