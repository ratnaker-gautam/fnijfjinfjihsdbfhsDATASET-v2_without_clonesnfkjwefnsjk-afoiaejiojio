//GPT-4o-mini DATASET v1.0 Category: Audio processing ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <sndfile.h>

#define MAX_VOLUME 1.0f

void mix_audio(SNDFILE *file1, SNDFILE *file2, SNDFILE *output_file, float volume1, float volume2) {
    float buffer1[1024];
    float buffer2[1024];
    float output_buffer[1024];
    
    sf_count_t readcount1, readcount2;
    while ((readcount1 = sf_readf_float(file1, buffer1, 1024)) > 0 &&
           (readcount2 = sf_readf_float(file2, buffer2, 1024)) > 0) {
        for (int i = 0; i < readcount1; i++) {
            output_buffer[i] = (buffer1[i] * volume1) + (buffer2[i] * volume2);
            // Clamp output to be within -1.0 to 1.0 range
            if (output_buffer[i] > 1.0f) {
                output_buffer[i] = 1.0f;
            } else if (output_buffer[i] < -1.0f) {
                output_buffer[i] = -1.0f;
            }
        }
        sf_writef_float(output_file, output_buffer, readcount1);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 5) {
        printf("Usage: %s <input_file1.wav> <input_file2.wav> <output_file.wav> <mix_volume>\n", argv[0]);
        return 1;
    }
    
    const char *input_file1 = argv[1];
    const char *input_file2 = argv[2];
    const char *output_file = argv[3];
    float mix_volume = atof(argv[4]);

    if (mix_volume < 0 || mix_volume > 1) {
        printf("Mix volume should be between 0 and 1.\n");
        return 1;
    }

    SF_INFO sfinfo1, sfinfo2, sfinfo_out;
    SNDFILE *file1 = sf_open(input_file1, SFM_READ, &sfinfo1);
    SNDFILE *file2 = sf_open(input_file2, SFM_READ, &sfinfo2);
    if (!file1 || !file2) {
        printf("Error opening input files.\n");
        return 1;
    }

    // Set up output file info based on input files
    sfinfo_out.samplerate = sfinfo1.samplerate;
    sfinfo_out.frames = 0;
    sfinfo_out.channels = sfinfo1.channels;
    sfinfo_out.format = SF_FORMAT_WAV | SF_FORMAT_FLOAT;

    SNDFILE *output_sf = sf_open(output_file, SFM_WRITE, &sfinfo_out);
    if (!output_sf) {
        printf("Error opening output file.\n");
        sf_close(file1);
        sf_close(file2);
        return 1;
    }

    // Mix audio, allowing the second file to maintain its volume
    float volume1 = MAX_VOLUME * mix_volume;
    float volume2 = MAX_VOLUME * (1 - mix_volume);

    mix_audio(file1, file2, output_sf, volume1, volume2);

    // Cleanup
    sf_close(file1);
    sf_close(file2);
    sf_close(output_sf);

    printf("Successfully mixed %s and %s into %s with volume %f.\n", input_file1, input_file2, output_file, mix_volume);
    return 0;
}