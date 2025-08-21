//GPT-4o-mini DATASET v1.0 Category: Audio processing ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#pragma pack(push, 1)
typedef struct {
    char chunkID[4];        // "RIFF"
    uint32_t chunkSize;
    char format[4];         // "WAVE"
    char subchunk1ID[4];    // "fmt "
    uint32_t subchunk1Size;
    uint16_t audioFormat;    // PCM = 1
    uint16_t numChannels;
    uint32_t sampleRate;
    uint32_t byteRate;       
    uint16_t blockAlign;     
    uint16_t bitsPerSample;  
    char subchunk2ID[4];     // "data"
    uint32_t subchunk2Size;  
} WAVHeader;

#pragma pack(pop)

void adjustAmplitude(const char* inputFile, const char* outputFile, float amplitudeFactor) {
    FILE *input = fopen(inputFile, "rb");
    if (!input) {
        perror("Unable to open input file");
        exit(EXIT_FAILURE);
    }

    WAVHeader header;
    if (fread(&header, sizeof(WAVHeader), 1, input) != 1) {
        perror("Error reading WAV header");
        fclose(input);
        exit(EXIT_FAILURE);
    }

    if (header.audioFormat != 1) {
        fprintf(stderr, "Only PCM format WAV files are supported\n");
        fclose(input);
        exit(EXIT_FAILURE);
    }

    size_t numSamples = header.subchunk2Size / (header.bitsPerSample / 8);
    size_t sampleSize = header.bitsPerSample / 8;
    
    void *buffer = malloc(header.subchunk2Size);
    if (!buffer) {
        perror("Memory allocation failed");
        fclose(input);
        exit(EXIT_FAILURE);
    }
    
    if (fread(buffer, header.subchunk2Size, 1, input) != 1) {
        perror("Error reading audio data");
        free(buffer);
        fclose(input);
        exit(EXIT_FAILURE);
    }
    fclose(input);

    // Adjust amplitude
    for (size_t i = 0; i < numSamples; ++i) {
        if (sampleSize == 1) {
            // 8-bit unsigned
            uint8_t *sample = (uint8_t *)buffer + i * sampleSize;
            int32_t newSample = (int32_t)((*sample - 128) * amplitudeFactor + 128);
            *sample = (uint8_t) (newSample > 255 ? 255 : (newSample < 0 ? 0 : newSample));
        } else if (sampleSize == 2) {
            // 16-bit signed
            int16_t *sample = (int16_t *)buffer + i;
            int32_t newSample = (int32_t)(*sample * amplitudeFactor);
            *sample = (int16_t) (newSample > 32767 ? 32767 : (newSample < -32768 ? -32768 : newSample));
        }
    }

    // Write modified audio to the output file
    FILE *output = fopen(outputFile, "wb");
    if (!output) {
        perror("Unable to open output file");
        free(buffer);
        exit(EXIT_FAILURE);
    }

    fwrite(&header, sizeof(WAVHeader), 1, output);
    fwrite(buffer, header.subchunk2Size, 1, output);
    
    fclose(output);
    free(buffer);
}

int main(int argc, char *argv[]) {
    if (argc != 4) {
        fprintf(stderr, "Usage: %s <input.wav> <output.wav> <amplitude_factor>\n", argv[0]);
        exit(EXIT_FAILURE);
    }
    
    float amplitudeFactor = atof(argv[3]);
    
    if (amplitudeFactor < 0) {
        fprintf(stderr, "Amplitude factor must be non-negative\n");
        exit(EXIT_FAILURE);
    }

    adjustAmplitude(argv[1], argv[2], amplitudeFactor);
    printf("Audio processing completed successfully. Output saved to %s\n", argv[2]);

    return 0;
}