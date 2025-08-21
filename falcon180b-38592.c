//Falcon-180B DATASET v1.0 Category: Data recovery tool ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>

#define BUFFER_SIZE 4096

// Function to read buffer from file
int readBuffer(int fd, char* buffer) {
    int bytesRead = 0;
    while (bytesRead < BUFFER_SIZE) {
        int result = read(fd, buffer + bytesRead, BUFFER_SIZE - bytesRead);
        if (result <= 0) {
            break;
        }
        bytesRead += result;
    }
    return bytesRead;
}

// Function to write buffer to file
int writeBuffer(int fd, char* buffer) {
    int bytesWritten = 0;
    while (bytesWritten < BUFFER_SIZE) {
        int result = write(fd, buffer + bytesWritten, BUFFER_SIZE - bytesWritten);
        if (result <= 0) {
            break;
        }
        bytesWritten += result;
    }
    return bytesWritten;
}

// Function to recover data from a file
void recoverData(char* inputFile, char* outputFile) {
    int inputFd = open(inputFile, O_RDONLY);
    if (inputFd == -1) {
        printf("Error: could not open input file.\n");
        exit(1);
    }

    int outputFd = open(outputFile, O_CREAT | O_WRONLY | O_TRUNC);
    if (outputFd == -1) {
        printf("Error: could not open output file.\n");
        close(inputFd);
        exit(1);
    }

    char buffer[BUFFER_SIZE];
    int bytesRead = 0;
    while ((bytesRead = readBuffer(inputFd, buffer)) > 0) {
        if (buffer[bytesRead - 1]!= '\0') {
            printf("Error: input file is corrupted.\n");
            close(inputFd);
            close(outputFd);
            remove(outputFile);
            exit(1);
        }
        if (writeBuffer(outputFd, buffer)!= bytesRead) {
            printf("Error: could not write to output file.\n");
            close(inputFd);
            close(outputFd);
            remove(outputFile);
            exit(1);
        }
    }

    close(inputFd);
    close(outputFd);
    printf("Data recovery successful.\n");
}

int main(int argc, char** argv) {
    if (argc!= 3) {
        printf("Usage: %s input_file output_file\n", argv[0]);
        exit(1);
    }

    recoverData(argv[1], argv[2]);
    return 0;
}