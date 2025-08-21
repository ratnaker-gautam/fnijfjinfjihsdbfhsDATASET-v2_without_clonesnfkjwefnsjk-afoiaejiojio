//GEMINI-pro DATASET v1.0 Category: Image Steganography ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef unsigned char byte;

void embed_message(char *filename, char *message) {
    FILE *image = fopen(filename, "rb+");
    if (image == NULL) {
        fprintf(stderr, "Error opening image file\n");
        return;
    }

    int width, height;
    fread(&width, sizeof(int), 1, image);
    fread(&height, sizeof(int), 1, image);

    int message_length = strlen(message);
    if (message_length > width * height * 3 / 8) {
        fprintf(stderr, "Message is too long\n");
        fclose(image);
        return;
    }

    byte *data = (byte *)malloc(width * height * 3);
    fread(data, 1, width * height * 3, image);

    int bit_index = 0;
    for (int i = 0; i < message_length; i++) {
        for (int j = 0; j < 8; j++) {
            int bit = (message[i] >> (7 - j)) & 1;
            data[bit_index / 8] = (data[bit_index / 8] & 0xfe) | bit;
            bit_index++;
        }
    }

    fseek(image, 0, SEEK_SET);
    fwrite(&width, sizeof(int), 1, image);
    fwrite(&height, sizeof(int), 1, image);
    fwrite(data, 1, width * height * 3, image);

    fclose(image);
    free(data);
}

void extract_message(char *filename) {
    FILE *image = fopen(filename, "rb");
    if (image == NULL) {
        fprintf(stderr, "Error opening image file\n");
        return;
    }

    int width, height;
    fread(&width, sizeof(int), 1, image);
    fread(&height, sizeof(int), 1, image);

    byte *data = (byte *)malloc(width * height * 3);
    fread(data, 1, width * height * 3, image);

    int bit_index = 0;
    char message[width * height * 3 / 8 + 1];
    memset(message, 0, sizeof(message));

    for (int i = 0;; i++) {
        for (int j = 0; j < 8; j++) {
            int bit = data[bit_index / 8] & 1;
            message[i] = (message[i] << 1) | bit;
            bit_index++;
            if (message[i] == 0) {
                goto end;
            }
        }
    }

end:
    fclose(image);
    free(data);

    printf("Extracted message: %s\n", message);
}

int main(int argc, char *argv[]) {
    if (argc < 3) {
        fprintf(stderr, "Usage: %s <image file> <message>\n", argv[0]);
        return 1;
    }

    if (strcmp(argv[1], "-e") == 0) {
        embed_message(argv[2], argv[3]);
    } else if (strcmp(argv[1], "-d") == 0) {
        extract_message(argv[2]);
    } else {
        fprintf(stderr, "Invalid command\n");
        return 1;
    }

    return 0;
}