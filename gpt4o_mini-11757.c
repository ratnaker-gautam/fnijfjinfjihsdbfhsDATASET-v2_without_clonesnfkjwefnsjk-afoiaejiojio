//GPT-4o-mini DATASET v1.0 Category: Audio processing ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <sndfile.h>

#define MAX_VOLUME 2.0 // Maximum volume scaling factor

void process_audio(const char *input_file, const char *output_file, float volume) {
    SNDFILE *infile, *outfile;
    SF_INFO sfinfo;

    // Open input file
    infile = sf_open(input_file, SFM_READ, &sfinfo);
    if (!infile) {
        fprintf(stderr, "Failed to open input file: %s\n", sf_strerror(NULL));
        exit(EXIT_FAILURE);
    }

    // Check if the audio format is supported
    if (sfinfo.format != (SF_FORMAT_WAV | SF_FORMAT_PCM_16)) {
        fprintf(stderr, "Unsupported format: only 16-bit PCM WAV files are supported.\n");
        sf_close(infile);
        exit(EXIT_FAILURE);
    }

    // Open output file
    outfile = sf_open(output_file, SFM_WRITE, &sfinfo);
    if (!outfile) {
        fprintf(stderr, "Failed to open output file: %s\n", sf_strerror(NULL));
        sf_close(infile);
        exit(EXIT_FAILURE);
    }

    // Allocate memory for audio sample buffer
    int buffer_size = 1024;
    short *buffer = (short *)malloc(buffer_size * sizeof(short));
    if (!buffer) {
        fprintf(stderr, "Memory allocation failed.\n");
        sf_close(infile);
        sf_close(outfile);
        exit(EXIT_FAILURE);
    }

    // Read, process, and write audio
    int read_count;
    while ((read_count = sf_readf_short(infile, buffer, buffer_size)) > 0) {
        // Apply volume adjustment
        for (int i = 0; i < read_count; i++) {
            float sample = buffer[i] * volume;
            // Clamp the sample value to the range of int16
            if (sample > 32767) {
                buffer[i] = 32767;
            } else if (sample < -32768) {
                buffer[i] = -32768;
            } else {
                buffer[i] = (short)sample;
            }
        }
        sf_writef_short(outfile, buffer, read_count);
    }

    // Clean up resources
    free(buffer);
    sf_close(infile);
    sf_close(outfile);

    printf("Audio processing completed successfully. Output saved to %s\n", output_file);
}

int main(int argc, char **argv) {
    if (argc != 4) {
        fprintf(stderr, "Usage: %s <input_wav_file> <output_wav_file> <volume_scale>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *input_file = argv[1];
    const char *output_file = argv[2];
    float volume = atof(argv[3]);

    // Validate volume scale
    if (volume < 0 || volume > MAX_VOLUME) {
        fprintf(stderr, "Volume scale must be between 0 and %.2f\n", MAX_VOLUME);
        return EXIT_FAILURE;
    }

    // Process the audio
    process_audio(input_file, output_file, volume);
    
    return EXIT_SUCCESS;
}