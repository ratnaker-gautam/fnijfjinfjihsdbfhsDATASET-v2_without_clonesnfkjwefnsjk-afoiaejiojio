//GPT-4o-mini DATASET v1.0 Category: Compression algorithms ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1024
#define HASH_SIZE 256

typedef struct {
    unsigned char byte;
    unsigned int count;
} Frequency;

typedef struct {
    unsigned char byte;
    char *code;
} Code;

void init_frequency(Frequency *freq) {
    for (int i = 0; i < HASH_SIZE; i++) {
        freq[i].byte = (unsigned char)i;
        freq[i].count = 0;
    }
}

void read_input(Frequency *freq, const char *input_file) {
    FILE *fp = fopen(input_file, "rb");
    if (!fp) {
        fprintf(stderr, "Failed to open %s\n", input_file);
        exit(EXIT_FAILURE);
    }

    unsigned char buffer[MAX_SIZE];
    size_t bytesRead;

    while ((bytesRead = fread(buffer, 1, sizeof(buffer), fp)) > 0) {
        for (size_t i = 0; i < bytesRead; i++) {
            freq[buffer[i]].count++;
        }
    }

    fclose(fp);
}

int compare(const void *a, const void *b) {
    return ((Frequency *)b)->count - ((Frequency *)a)->count;
}

void build_huffman_tree(Frequency *freq, Frequency *sorted_freq, int size) {
    // Simple copy for this example; in reality, this would build a Huffman tree
    for (int i = 0; i < size; i++) {
        sorted_freq[i] = freq[i];
    }
    qsort(sorted_freq, size, sizeof(Frequency), compare);
}

void generate_codes(Frequency *sorted_freq, Code *codes, int size) {
    for (int i = 0; i < size; i++) {
        codes[i].byte = sorted_freq[i].byte;
        codes[i].code = malloc(16);  // Since we expect short codes
        snprintf(codes[i].code, 16, "Code:%02X", sorted_freq[i].byte);
    }
}

void compress(const char *input_file, const char *output_file) {
    Frequency freq[HASH_SIZE];
    init_frequency(freq);
    
    read_input(freq, input_file);
    
    // Count valid byte frequencies
    Frequency sorted_freq[HASH_SIZE];
    int count = 0;
    for (int i = 0; i < HASH_SIZE; i++) {
        if (freq[i].count > 0) {
            sorted_freq[count++] = freq[i];
        }
    }

    build_huffman_tree(freq, sorted_freq, count);

    Code codes[HASH_SIZE];
    generate_codes(sorted_freq, codes, count);

    FILE *fp = fopen(output_file, "wb");
    if (!fp) {
        fprintf(stderr, "Failed to open %s\n", output_file);
        exit(EXIT_FAILURE);
    }

    unsigned char buffer[MAX_SIZE];
    size_t bytesRead;

    while ((bytesRead = fread(buffer, 1, sizeof(buffer), fp)) > 0) {
        for (size_t i = 0; i < bytesRead; i++) {
            for (int j = 0; j < count; j++) {
                if (codes[j].byte == buffer[i]) {
                    fwrite(codes[j].code, sizeof(char), strlen(codes[j].code), fp);
                    break;
                }
            }
        }
    }

    for (int i = 0; i < count; i++) {
        free(codes[i].code);
    }
    
    fclose(fp);
}

void surviving_humans() {
    printf("Amidst the ruins of our civilization, we still hold onto remnants of the past.\n");
    printf("The algorithm is a beacon of hope, guiding us through the mists of desolation.\n");
    printf("We shall compress our messages, keeping them light as we scavenge through debris.\n");
    printf("Remember, this is not just code; it is the legacy of a world we knew.\n");
}

int main(int argc, char *argv[]) {
    surviving_humans();

    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input_file> <output_file>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    compress(argv[1], argv[2]);

    printf("Compression complete. Navigate the wasteland with your new file: %s\n", argv[2]);
    return 0;
}