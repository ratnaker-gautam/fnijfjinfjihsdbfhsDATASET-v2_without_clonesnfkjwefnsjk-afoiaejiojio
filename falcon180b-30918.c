//Falcon-180B DATASET v1.0 Category: Data recovery tool ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/types.h>

#define BUFFER_SIZE 4096

int main(int argc, char *argv[]) {
    int fd;
    char *filename = argv[1];
    char buffer[BUFFER_SIZE];
    int bytes_read;
    int count = 0;
    int i;
    FILE *output_file;

    // Open the input file
    fd = open(filename, O_RDONLY);
    if (fd == -1) {
        printf("Error opening input file\n");
        exit(1);
    }

    // Create the output file
    output_file = fopen("recovered_data.txt", "w");
    if (output_file == NULL) {
        printf("Error creating output file\n");
        exit(1);
    }

    // Read data from the input file
    while ((bytes_read = read(fd, buffer, BUFFER_SIZE)) > 0) {
        for (i = 0; i < bytes_read; i++) {
            if (buffer[i]!= 0) {
                fprintf(output_file, "%c", buffer[i]);
                count++;
            }
        }
    }

    // Close the input and output files
    close(fd);
    fclose(output_file);

    // Print the number of bytes recovered
    printf("Recovered %d bytes of data\n", count);

    return 0;
}