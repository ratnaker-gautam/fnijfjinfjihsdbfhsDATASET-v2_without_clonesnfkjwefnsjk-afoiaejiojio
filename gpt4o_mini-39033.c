//GPT-4o-mini DATASET v1.0 Category: Audio processing ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <SDL2/SDL.h>

void apply_volume_adjustment(Uint8 *audio_buf, Uint32 length, float volume) {
    for (Uint32 i = 0; i < length; i++) {
        audio_buf[i] = (Uint8)(audio_buf[i] * volume);
    }
}

int save_wav(const char *filename, Uint8 *audio_buf, SDL_AudioSpec *spec, Uint32 length) {
    FILE *fp = fopen(filename, "wb");
    if (!fp) {
        fprintf(stderr, "Could not open file %s for writing\n", filename);
        return -1;
    }

    // Write WAV header
    fwrite("RIFF", 4, 1, fp);
    Uint32 chunk_size = 36 + length;
    fwrite(&chunk_size, sizeof(Uint32), 1, fp);
    fwrite("WAVE", 4, 1, fp);
    fwrite("fmt ", 4, 1, fp);
    Uint32 fmt_chunk_size = 16;
    fwrite(&fmt_chunk_size, sizeof(Uint32), 1, fp);
    Uint16 audio_format = 1; // PCM
    fwrite(&audio_format, sizeof(Uint16), 1, fp);
    fwrite(&spec->channels, sizeof(Uint16), 1, fp);
    fwrite(&spec->freq, sizeof(Uint32), 1, fp);
    Uint32 byte_rate = spec->freq * spec->channels * (spec->format == AUDIO_S16 ? 2 : 1);
    fwrite(&byte_rate, sizeof(Uint32), 1, fp);
    Uint16 block_align = spec->channels * (spec->format == AUDIO_S16 ? 2 : 1);
    fwrite(&block_align, sizeof(Uint16), 1, fp);
    Uint16 bits_per_sample = (spec->format == AUDIO_S16) ? 16 : 8;
    fwrite(&bits_per_sample, sizeof(Uint16), 1, fp);
    fwrite("data", 4, 1, fp);
    fwrite(&length, sizeof(Uint32), 1, fp);
    fwrite(audio_buf, 1, length, fp);

    fclose(fp);
    return 0;
}

int main(int argc, char *argv[]) {
    if (argc < 4) {
        printf("Usage: %s <input.wav> <output.wav> <volume_factor>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *input_file = argv[1];
    const char *output_file = argv[2];
    float volume_factor = atof(argv[3]);

    SDL_AudioSpec spec;
    Uint8 *audio_buf;
    Uint32 audio_len;

    // Open the audio file
    if (SDL_LoadWAV(input_file, &spec, &audio_buf, &audio_len) == NULL) {
        fprintf(stderr, "Could not open WAV file: %s\n", SDL_GetError());
        return EXIT_FAILURE;
    }

    // Ensure that volume_factor is between 0 and 1
    if (volume_factor < 0.0f || volume_factor > 1.0f) {
        fprintf(stderr, "Volume factor must be between 0 and 1\n");
        SDL_FreeWAV(audio_buf);
        return EXIT_FAILURE;
    }

    // Process audio buffer
    apply_volume_adjustment(audio_buf, audio_len, volume_factor);

    // Save the modified audio buffer to a new WAV file
    if (save_wav(output_file, audio_buf, &spec, audio_len) != 0) {
        SDL_FreeWAV(audio_buf);
        return EXIT_FAILURE;
    }

    printf("Audio processing complete! Modified file saved as: %s\n", output_file);
    
    SDL_FreeWAV(audio_buf);
    return EXIT_SUCCESS;
}