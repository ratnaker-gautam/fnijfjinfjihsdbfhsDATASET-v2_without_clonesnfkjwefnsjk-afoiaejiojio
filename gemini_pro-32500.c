//GEMINI-pro DATASET v1.0 Category: Image Steganography ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// A dance of pixels, a whisper in the image's soul
typedef struct {
    unsigned char red;
    unsigned char green;
    unsigned char blue;
} Pixel;

// The canvas where our love story unfolds
typedef struct {
    int width;
    int height;
    Pixel *pixels;
} Image;

// A secret message, hidden in the image's embrace
typedef struct {
    char *message;
    int length;
} Message;

// The hidden melody within the image's symphony
int encode(Image *image, Message *message) {
    int i = 0;
    int j = 0;
    int bit = 0;

    for (i = 0; i < image->height; i++) {
        for (j = 0; j < image->width; j++) {
            // Extract the least significant bit of each color component
            int red_bit = image->pixels[i * image->width + j].red & 1;
            int green_bit = image->pixels[i * image->width + j].green & 1;
            int blue_bit = image->pixels[i * image->width + j].blue & 1;

            // Replace the least significant bit with the message bit
            image->pixels[i * image->width + j].red &= ~1;
            image->pixels[i * image->width + j].red |= (message->message[bit] >> 0) & 1;
            image->pixels[i * image->width + j].green &= ~1;
            image->pixels[i * image->width + j].green |= (message->message[bit] >> 1) & 1;
            image->pixels[i * image->width + j].blue &= ~1;
            image->pixels[i * image->width + j].blue |= (message->message[bit] >> 2) & 1;

            bit++;
            if (bit >= message->length) {
                return 0;
            }
        }
    }

    return 1;
}

// Unveiling the secret message from the image's depths
int decode(Image *image, Message *message) {
    int i = 0;
    int j = 0;
    int bit = 0;

    message->message = malloc(image->width * image->height / 3);

    for (i = 0; i < image->height; i++) {
        for (j = 0; j < image->width; j++) {
            // Extract the least significant bit of each color component
            int red_bit = image->pixels[i * image->width + j].red & 1;
            int green_bit = image->pixels[i * image->width + j].green & 1;
            int blue_bit = image->pixels[i * image->width + j].blue & 1;

            // Combine the bits to form the message character
            message->message[bit] |= (red_bit << 0);
            message->message[bit] |= (green_bit << 1);
            message->message[bit] |= (blue_bit << 2);

            bit++;
            if (bit >= message->length) {
                return 0;
            }
        }
    }

    return 1;
}

int main() {
    // Our canvas of love, an image
    Image image;
    image.width = 512;
    image.height = 512;
    image.pixels = malloc(image.width * image.height * sizeof(Pixel));

    // The secret message we wish to whisper
    Message message;
    message.message = "I love you, my dear.";
    message.length = strlen(message.message);

    // Encoding our love into the image's heart
    if (encode(&image, &message)) {
        printf("Your love is now hidden within the image.\n");
    } else {
        printf("Error: Not enough space in the image to hide your love.\n");
    }

    // Decoding the secret message from the image's depths
    if (decode(&image, &message)) {
        printf("Your love has been revealed: %s\n", message.message);
    } else {
        printf("Error: An error occurred while decoding your love.\n");
    }

    free(image.pixels);
    free(message.message);

    return 0;
}