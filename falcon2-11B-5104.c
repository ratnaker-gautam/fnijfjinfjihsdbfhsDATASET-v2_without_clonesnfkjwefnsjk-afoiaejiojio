//Falcon2-11B DATASET v1.0 Category: Image Steganography ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

#define FILE_NAME "image.jpg"
#define STEGANO_FILE_NAME "stegano.jpg"

int main() {
    int file_size = 0;
    int image_fd, stegano_fd;
    char* image_buffer = NULL;
    char* stegano_buffer = NULL;
    unsigned char* stegano_data;
    char stegano_file_name[100];

    FILE* image_fp;
    FILE* stegano_fp;
    char* stegano_data_str;
    int stegano_data_len;

    // Open the input image file
    image_fd = open(FILE_NAME, O_RDONLY);
    if (image_fd == -1) {
        perror("Failed to open input image file");
        exit(EXIT_FAILURE);
    }

    image_buffer = malloc(sizeof(char) * (1000000));
    if (image_buffer == NULL) {
        perror("Failed to allocate memory for image buffer");
        exit(EXIT_FAILURE);
    }

    // Read the image file into the buffer
    if (read(image_fd, image_buffer, sizeof(char) * (1000000)) == -1) {
        perror("Failed to read image file");
        exit(EXIT_FAILURE);
    }

    file_size = sizeof(char) * (1000000);

    // Close the input image file
    close(image_fd);

    // Open the output stegano file
    stegano_fd = open(STEGANO_FILE_NAME, O_WRONLY | O_CREAT, 0666);
    if (stegano_fd == -1) {
        perror("Failed to open output stegano file");
        exit(EXIT_FAILURE);
    }

    // Write the steganographic data into the output stegano file
    stegano_buffer = malloc(sizeof(char) * (1000000));
    if (stegano_buffer == NULL) {
        perror("Failed to allocate memory for stegano buffer");
        exit(EXIT_FAILURE);
    }

    // Write the steganographic data into the buffer
    stegano_data = (unsigned char*)malloc(sizeof(unsigned char) * (1000000));
    if (stegano_data == NULL) {
        perror("Failed to allocate memory for stegano data");
        exit(EXIT_FAILURE);
    }

    memset(stegano_buffer, 0, sizeof(char) * (1000000));
    memset(stegano_data, 0, sizeof(unsigned char) * (1000000));

    // Decode the steganographic data
    stegano_data_str = "stegano_data";
    stegano_data_len = strlen(stegano_data_str);
    stegano_data = (unsigned char*)malloc(sizeof(unsigned char) * (1000000));
    if (stegano_data == NULL) {
        perror("Failed to allocate memory for stegano data");
        exit(EXIT_FAILURE);
    }
    strcpy((char*)stegano_data, stegano_data_str);
    stegano_data_len = strlen(stegano_data);
    if (stegano_data_len > 0) {
        for (int i = 0; i < stegano_data_len; i++) {
            stegano_data[i] = (unsigned char)stegano_data[i];
        }
    }

    if (write(stegano_fd, stegano_data, sizeof(unsigned char) * (1000000)) == -1) {
        perror("Failed to write steganographic data to output stegano file");
        exit(EXIT_FAILURE);
    }

    close(stegano_fd);

    printf("Steganographic data written to %s\n", STEGANO_FILE_NAME);

    return 0;
}