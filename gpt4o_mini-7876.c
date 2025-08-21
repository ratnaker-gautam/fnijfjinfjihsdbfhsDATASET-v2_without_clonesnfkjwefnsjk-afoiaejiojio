//GPT-4o-mini DATASET v1.0 Category: Metadata Extractor ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

// WAV file header structure
typedef struct {
    char riff[4];       // "RIFF"
    uint32_t size;      // File size minus 8 bytes
    char wave[4];       // "WAVE"
    char fmt[4];        // "fmt "
    uint32_t fmt_size;  // Length of the format data
    uint16_t audio_format; // Audio format (1 for PCM)
    uint16_t num_channels; // Number of channels
    uint32_t sample_rate;  // Sample Rate
    uint32_t byte_rate;     // Bytes per second
    uint16_t block_align;   // Block alignment
    uint16_t bits_per_sample; // Bits per sample
    char data[4];         // "data"
    uint32_t data_size;   // Size of the data section
} wav_header;

// Function to read the WAV file header and display metadata
void extract_wav_metadata(const char *filename) {
    FILE *file = fopen(filename, "rb");
    
    if (!file) {
        perror("Error opening file");
        return;
    }
    
    wav_header header;
    fread(&header, sizeof(header), 1, file);
    
    if (strncmp(header.riff, "RIFF", 4) != 0 || strncmp(header.wave, "WAVE", 4) != 0) {
        printf("Not a valid WAV file.\n");
        fclose(file);
        return;
    }
    
    printf("WAV Metadata for file '%s':\n", filename);
    printf("Sample Rate: %u Hz\n", header.sample_rate);
    printf("Bit Depth: %u bits\n", header.bits_per_sample);
    printf("Number of Channels: %u\n", header.num_channels);
    
    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <wav-file1> <wav-file2> ...\n", argv[0]);
        return 1;
    }
    
    for (int i = 1; i < argc; i++) {
        printf("\nProcessing file: %s\n", argv[i]);
        extract_wav_metadata(argv[i]);
    }
    
    return 0;
}