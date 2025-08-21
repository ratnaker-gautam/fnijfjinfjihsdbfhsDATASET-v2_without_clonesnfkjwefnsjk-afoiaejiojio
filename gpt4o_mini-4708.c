//GPT-4o-mini DATASET v1.0 Category: Data recovery tool ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>

#define BLOCK_SIZE 512
#define SIGNATURE_SIZE 4
#define BUFFER_SIZE (BLOCK_SIZE * 10)
#define MAX_FILES 100

typedef struct {
    char name[256];
    long offset;
} File;

void print_help() {
    printf("Usage: data_recovery_tool <device_file>\n");
    printf("Example: data_recovery_tool /dev/sdb\n");
}

void recover_file(const char *device, long offset, const char *file_name) {
    int fd = open(device, O_RDONLY);
    if (fd < 0) {
        perror("Error opening device");
        return;
    }

    char buffer[BUFFER_SIZE];
    lseek(fd, offset, SEEK_SET);
    ssize_t bytes_read = read(fd, buffer, BUFFER_SIZE);
    if (bytes_read > 0) {
        char output_file[300];
        snprintf(output_file, sizeof(output_file), "recovered_%s", file_name);
        FILE *out = fopen(output_file, "wb");
        if (out) {
            fwrite(buffer, 1, bytes_read, out);
            fclose(out);
            printf("Recovered file: %s\n", output_file);
        } else {
            perror("Error creating output file");
        }
    }
    close(fd);
}

void search_files(const char *device) {
    unsigned char *signatures[] = {
        (unsigned char *)"\xFF\xD8\xFF", // JPEG
        (unsigned char *)"\x89\x50\x4E\x47", // PNG
        (unsigned char *)"\x25\x50\x44\x46", // PDF
    };

    char *file_names[] = {
        "image.jpg",
        "image.png",
        "document.pdf",
    };

    int num_signatures = sizeof(signatures) / sizeof(signatures[0]);
    File recovered_files[MAX_FILES];
    int count = 0;

    int fd = open(device, O_RDONLY);
    if (fd < 0) {
        perror("Error opening device");
        return;
    }

    unsigned char *buffer = (unsigned char *)malloc(BUFFER_SIZE);
    if (!buffer) {
        perror("Memory allocation error");
        close(fd);
        return;
    }

    off_t size = lseek(fd, 0, SEEK_END);
    lseek(fd, 0, SEEK_SET);

    for (off_t i = 0; i < size; i += BLOCK_SIZE) {
        read(fd, buffer, BLOCK_SIZE);
        for (int j = 0; j < num_signatures; j++) {
            if (memcmp(buffer, signatures[j], SIGNATURE_SIZE) == 0) {
                if (count < MAX_FILES) {
                    strncpy(recovered_files[count].name, file_names[j], sizeof(recovered_files[count].name) - 1);
                    recovered_files[count].offset = i;
                    count++;
                    printf("Found signature: %s at offset: %ld\n", recovered_files[count - 1].name, i);
                }
            }
        }
    }

    for (int i = 0; i < count; i++) {
        recover_file(device, recovered_files[i].offset, recovered_files[i].name);
    }

    free(buffer);
    close(fd);
}

int main(int argc, char **argv) {
    if (argc != 2) {
        print_help();
        return 1;
    }

    search_files(argv[1]);
    return 0;
}