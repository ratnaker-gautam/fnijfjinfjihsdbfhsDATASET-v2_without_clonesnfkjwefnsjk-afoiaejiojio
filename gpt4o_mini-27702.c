//GPT-4o-mini DATASET v1.0 Category: Digital signal processing ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define SAMPLE_RATE 44100
#define FREQUENCY 440.0 // A4 note
#define DURATION 2.0 // 2 seconds
#define PI 3.14159265358979323846

// Function to generate a sine wave
void generate_sine_wave(double *buffer, int sample_count, double frequency, double sample_rate) {
    for (int i = 0; i < sample_count; i++) {
        buffer[i] = sin(2 * PI * frequency * ((double)i / sample_rate));
    }
}

// Function to normalize audio samples
void normalize_audio(double *buffer, int sample_count, double normalization_factor) {
    for (int i = 0; i < sample_count; i++) {
        buffer[i] = buffer[i] * normalization_factor;
    }
}

// Function to write audio data to a WAV file
void write_wav_file(const char *filename, double *buffer, int sample_count) {
    FILE *wav_file = fopen(filename, "wb");
    if (!wav_file) {
        fprintf(stderr, "Error opening file for writing: %s\n", filename);
        return;
    }

    // WAV header
    unsigned char header[44];
    int byte_rate = SAMPLE_RATE * sizeof(short);

    // Fill in the WAV header
    // RIFF header
    header[0] = 'R'; header[1] = 'I'; header[2] = 'F'; header[3] = 'F';
    int chunk_size = 36 + sample_count * sizeof(short);
    header[4] = (chunk_size & 0xFF);
    header[5] = ((chunk_size >> 8) & 0xFF);
    header[6] = ((chunk_size >> 16) & 0xFF);
    header[7] = ((chunk_size >> 24) & 0xFF);
    
    // WAVE header
    header[8] = 'W'; header[9] = 'A'; header[10] = 'V'; header[11] = 'E';
    
    // fmt chunk
    header[12] = 'f'; header[13] = 'm'; header[14] = 't'; header[15] = ' ';
    int subchunk1_size = 16; // for PCM
    header[16] = (subchunk1_size & 0xFF);
    header[17] = ((subchunk1_size >> 8) & 0xFF);
    header[18] = ((subchunk1_size >> 16) & 0xFF);
    header[19] = ((subchunk1_size >> 24) & 0xFF);
    header[20] = 1; // PCM
    header[21] = 0; // Mono
    header[22] = (SAMPLE_RATE & 0xFF);
    header[23] = ((SAMPLE_RATE >> 8) & 0xFF);
    header[24] = ((SAMPLE_RATE >> 16) & 0xFF);
    header[25] = ((SAMPLE_RATE >> 24) & 0xFF);
    header[26] = (byte_rate & 0xFF);
    header[27] = ((byte_rate >> 8) & 0xFF);
    header[28] = ((byte_rate >> 16) & 0xFF);
    header[29] = ((byte_rate >> 24) & 0xFF);
    header[30] = 2; // Block align
    header[31] = 16; // Bits per sample

    // data chunk
    header[32] = 'd'; header[33] = 'a'; header[34] = 't'; header[35] = 'a';
    header[36] = (sample_count * sizeof(short) & 0xFF);
    header[37] = ((sample_count * sizeof(short) >> 8) & 0xFF);
    header[38] = ((sample_count * sizeof(short) >> 16) & 0xFF);
    header[39] = ((sample_count * sizeof(short) >> 24) & 0xFF);

    fwrite(header, sizeof(unsigned char), 44, wav_file);

    // Convert double samples to short and write to file
    for (int i = 0; i < sample_count; i++) {
        short sample = (short)(buffer[i] * 32767); // Convert to 16-bit signed integer
        fwrite(&sample, sizeof(short), 1, wav_file);
    }

    fclose(wav_file);
}

// Main program
int main() {
    int sample_count = (int)(DURATION * SAMPLE_RATE);
    double *buffer = (double *)malloc(sample_count * sizeof(double));
    if (buffer == NULL) {
        fprintf(stderr, "Memory allocation failed.\n");
        return 1;
    }

    generate_sine_wave(buffer, sample_count, FREQUENCY, SAMPLE_RATE);
    normalize_audio(buffer, sample_count, 0.5); // Normalize to half the maximum amplitude
    write_wav_file("sine_wave.wav", buffer, sample_count);

    free(buffer);
    printf("Sine wave WAV file generated: sine_wave.wav\n");
    return 0;
}