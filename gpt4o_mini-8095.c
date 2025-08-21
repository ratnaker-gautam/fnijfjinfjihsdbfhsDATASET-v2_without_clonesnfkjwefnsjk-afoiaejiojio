//GPT-4o-mini DATASET v1.0 Category: Data recovery tool ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>

#define BLOCK_SIZE 512
#define MAX_FILES 100
#define FILENAME_LEN 256

typedef struct {
    char filename[FILENAME_LEN];
    off_t offset;
    size_t length;
} RecoverableFile;

void print_usage() {
    printf("Usage: data_recovery <disk_image>\n");
}

void list_recoverable_files(RecoverableFile *files, int count) {
    printf("Recoverable Files:\n");
    for (int i = 0; i < count; i++) {
        printf("%d: %s (Offset: %lld, Length: %lu bytes)\n", i + 1,
               files[i].filename, (long long)files[i].offset, files[i].length);
    }
}

int recover_file(const char *disk_image, RecoverableFile *file) {
    int image_fd = open(disk_image, O_RDONLY);
    if (image_fd < 0) {
        perror("Error opening disk image");
        return -1;
    }

    char *buffer = malloc(file->length);
    if (!buffer) {
        perror("Memory allocation failed");
        close(image_fd);
        return -1;
    }

    lseek(image_fd, file->offset, SEEK_SET);
    ssize_t bytes_read = read(image_fd, buffer, file->length);
    if (bytes_read < 0) {
        perror("Error reading disk image");
        free(buffer);
        close(image_fd);
        return -1;
    }

    // Save the recovered file
    FILE *out_file = fopen(file->filename, "wb");
    if (!out_file) {
        perror("Error creating recovery file");
        free(buffer);
        close(image_fd);
        return -1;
    }

    fwrite(buffer, bytes_read, 1, out_file);
    printf("Recovered: %s (Recovered %zu bytes)\n", file->filename, bytes_read);

    fclose(out_file);
    free(buffer);
    close(image_fd);
    return 0;
}

void mock_data_recovery(RecoverableFile *files, int *count) {
    // Simulated recovered files for demonstration
    strcpy(files[(*count)++].filename, "recovered_file_1.txt");
    files[*count - 1].offset = BLOCK_SIZE * 10;
    files[*count - 1].length = BLOCK_SIZE * 5;

    strcpy(files[(*count)++].filename, "recovered_file_2.bin");
    files[*count - 1].offset = BLOCK_SIZE * 20;
    files[*count - 1].length = BLOCK_SIZE * 10;

    strcpy(files[(*count)++].filename, "recovered_file_3.doc");
    files[*count - 1].offset = BLOCK_SIZE * 30;
    files[*count - 1].length = BLOCK_SIZE * 2;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        print_usage();
        return EXIT_FAILURE;
    }

    const char *disk_image = argv[1];
    RecoverableFile recoverable_files[MAX_FILES];
    int file_count = 0;

    // Simulate recoverable files (in a real case this would involve scanning the disk)
    mock_data_recovery(recoverable_files, &file_count);
    list_recoverable_files(recoverable_files, file_count);

    char choice;
    do {
        int file_index = 0;
        printf("Select a file to recover (1-%d), or 'q' to quit: ", file_count);
        choice = getchar();

        if (choice >= '1' && choice <= '0' + file_count) {
            file_index = choice - '1';
            recover_file(disk_image, &recoverable_files[file_index]);
        }

        // Clear the input buffer after reading a single character
        while (getchar() != '\n');

    } while (choice != 'q');

    printf("Exiting data recovery tool. Remember, the bits are always on your side!\n");
    return EXIT_SUCCESS;
}