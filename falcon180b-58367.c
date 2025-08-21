//Falcon-180B DATASET v1.0 Category: Data recovery tool ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>

#define BUFFER_SIZE 4096

void print_usage() {
    printf("Usage:./data_recovery <device> <output_file>\n");
}

int main(int argc, char *argv[]) {
    if (argc!= 3) {
        print_usage();
        return 1;
    }

    int device = open(argv[1], O_RDONLY);
    if (device == -1) {
        printf("Error: Could not open device.\n");
        return 1;
    }

    FILE *output_file = fopen(argv[2], "wb");
    if (output_file == NULL) {
        printf("Error: Could not open output file.\n");
        close(device);
        return 1;
    }

    char buffer[BUFFER_SIZE];
    int bytes_read = 0;
    while ((bytes_read = read(device, buffer, BUFFER_SIZE)) > 0) {
        fwrite(buffer, 1, bytes_read, output_file);
    }

    if (bytes_read == -1) {
        printf("Error: Could not read from device.\n");
        fclose(output_file);
        close(device);
        return 1;
    }

    fclose(output_file);
    close(device);
    printf("Data recovery successful!\n");
    return 0;
}