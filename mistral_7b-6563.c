//MISTRAL-7B DATASET v1.0 Category: Compression algorithms ; Style: retro
#include <stdio.h>
#include <stdlib.h>

#define BUF_SIZE 1024

typedef struct {
    unsigned char data;
    unsigned char count;
} RLE_PACKET;

int main(int argc, char *argv[]) {
    FILE *input = NULL, *output = NULL;
    RLE_PACKET packet;
    char buffer[BUF_SIZE];
    int index = 0, length = 0;

    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input_file> <output_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    input = fopen(argv[1], "rb");
    if (input == NULL) {
        perror("Error opening input file");
        return EXIT_FAILURE;
    }

    output = fopen(argv[2], "wb");
    if (output == NULL) {
        perror("Error opening output file");
        fclose(input);
        return EXIT_FAILURE;
    }

    while ((length = fread(buffer, 1, BUF_SIZE, input)) > 0) {
        for (index = 0; index < length; index++) {
            packet.data = buffer[index];
            if (index < length - 1 && packet.data == buffer[index + 1]) {
                packet.count++;
                index++;
            } else {
                fwrite(&packet, sizeof(RLE_PACKET), 1, output);
                if (packet.count > 0) {
                    packet.data = packet.data ^ 0x20;
                    fwrite(&packet.count, sizeof(unsigned char), 1, output);
                }
                packet.count = 0;
            }
        }
    }

    if (packet.count > 0) {
        packet.data = packet.data ^ 0x20;
        fwrite(&packet, sizeof(RLE_PACKET), 1, output);
        fwrite(&packet.count, sizeof(unsigned char), 1, output);
    }

    fclose(input);
    fclose(output);

    return EXIT_SUCCESS;
}