//Falcon2-11B DATASET v1.0 Category: File Encyptor ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <pthread.h>

const char *key = "secret";

void* encrypt(void* file) {
    int fd = *(int*)file;
    int len = lseek(fd, 0, SEEK_END);
    char* buffer = (char*)malloc(len);
    if (!buffer) {
        printf("Error allocating memory\n");
        return NULL;
    }
    int offset = 0;
    while (offset < len) {
        char c = fgetc(fd);
        int i;
        for (i = 0; i < 16; i++) {
            int j = (i % 2)? i / 2 : i / 2 + 1;
            int k = (i % 4)? i / 4 : i / 4 + 1;
            int r = c ^ (j ^ k);
            buffer[offset] = r % 256;
        }
        offset++;
    }
    close(fd);
    int new_fd = open(file, O_CREAT | O_WRONLY | O_TRUNC, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);
    if (new_fd == -1) {
        printf("Error opening file for writing\n");
        return NULL;
    }
    int bytes_written = write(new_fd, buffer, len);
    if (bytes_written!= len) {
        printf("Error writing to file\n");
        return NULL;
    }
    free(buffer);
    return NULL;
}

int main(int argc, char* argv[]) {
    if (argc!= 3) {
        printf("Usage: %s <input file> <output file>\n", argv[0]);
        return 1;
    }
    const char* input_file = argv[1];
    const char* output_file = argv[2];
    int input_fd = open(input_file, O_RDONLY);
    if (input_fd == -1) {
        printf("Error opening input file\n");
        return 1;
    }
    int output_fd = open(output_file, O_CREAT | O_WRONLY | O_TRUNC, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);
    if (output_fd == -1) {
        printf("Error opening output file\n");
        return 1;
    }
    struct stat stat_buf;
    if (fstat(input_fd, &stat_buf) == -1) {
        printf("Error getting file stats\n");
        return 1;
    }
    int len = stat_buf.st_size;
    char* buffer = (char*)malloc(len);
    if (!buffer) {
        printf("Error allocating memory\n");
        return 1;
    }
    int offset = 0;
    while (offset < len) {
        int bytes_read = read(input_fd, buffer + offset, len - offset);
        if (bytes_read == -1) {
            printf("Error reading from input file\n");
            return 1;
        }
        if (bytes_read == 0) {
            break;
        }
        if (offset + bytes_read > len) {
            bytes_read = len - offset;
        }
        pthread_t thread;
        if (pthread_create(&thread, NULL, encrypt, &output_fd)!= 0) {
            printf("Error creating thread\n");
            return 1;
        }
        pthread_join(thread, NULL);
    }
    close(input_fd);
    close(output_fd);
    free(buffer);
    return 0;
}