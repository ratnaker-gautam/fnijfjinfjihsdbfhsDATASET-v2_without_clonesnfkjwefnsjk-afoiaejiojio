//GPT-4o-mini DATASET v1.0 Category: Data recovery tool ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>

#define BLOCK_SIZE 512
#define MAGIC_NUM 0xDEADBEEF

typedef struct {
    int magic;
    char filename[256];
    long file_size;
} FileHeader;

void recover_data(const char *device) {
    int fd = open(device, O_RDONLY);
    if (fd < 0) {
        perror("Failed to open device");
        return;
    }

    char buffer[BLOCK_SIZE];
    FileHeader header;
    
    lseek(fd, 0, SEEK_SET);

    while (read(fd, buffer, BLOCK_SIZE) > 0) {
        memcpy(&header, buffer, sizeof(FileHeader));
        
        if (header.magic == MAGIC_NUM) {
            printf("Recovering file: %s of size: %ld bytes\n", header.filename, header.file_size);

            FILE *outfile = fopen(header.filename, "wb");
            if (!outfile) {
                perror("Failed to create output file");
                break;
            }

            long bytes_left = header.file_size;
            long offset = lseek(fd, 0, SEEK_CUR); // Current position

            while (bytes_left > 0) {
                size_t to_read = (bytes_left < BLOCK_SIZE) ? bytes_left : BLOCK_SIZE;
                lseek(fd, offset, SEEK_SET);
                read(fd, buffer, to_read);
                fwrite(buffer, 1, to_read, outfile);
                bytes_left -= to_read;
                offset += to_read;
            }

            fclose(outfile);
            printf("File %s successfully recovered.\n", header.filename);
        }
    }

    close(fd);
}

void print_usage(const char *prog_name) {
    printf("Usage: %s <device>\n", prog_name);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        print_usage(argv[0]);
        return EXIT_FAILURE;
    }

    recover_data(argv[1]);

    return EXIT_SUCCESS;
}