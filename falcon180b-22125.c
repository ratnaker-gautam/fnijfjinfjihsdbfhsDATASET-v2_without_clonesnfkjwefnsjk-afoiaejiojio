//Falcon-180B DATASET v1.0 Category: Data recovery tool ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>

#define BUFFER_SIZE 1024

typedef struct {
    char *file_name;
    int file_size;
    char *data;
} file_t;

int main(int argc, char **argv) {
    if (argc!= 2) {
        printf("Usage: %s <device>\n", argv[0]);
        return 1;
    }

    int device = open(argv[1], O_RDONLY);
    if (device == -1) {
        printf("Error opening device.\n");
        return 1;
    }

    printf("Scanning device...\n");

    file_t *files = NULL;
    int num_files = 0;

    while (1) {
        char buffer[BUFFER_SIZE];
        int bytes_read = read(device, buffer, BUFFER_SIZE);
        if (bytes_read == -1) {
            printf("Error reading device.\n");
            break;
        }

        if (bytes_read == 0) {
            break;
        }

        char *file_name_start = strstr(buffer, "FILE:");
        if (file_name_start == NULL) {
            continue;
        }

        char *file_size_start = strstr(file_name_start, "SIZE:");
        if (file_size_start == NULL) {
            continue;
        }

        char *data_start = strstr(file_size_start, "DATA:");
        if (data_start == NULL) {
            continue;
        }

        char *file_name_end = strchr(file_name_start, '\n');
        char *file_size_end = strchr(file_size_start, '\n');
        char *data_end = strchr(data_start, '\n');

        if (file_name_end == NULL || file_size_end == NULL || data_end == NULL) {
            continue;
        }

        *file_name_end = '\0';
        *file_size_end = '\0';
        *data_end = '\0';

        int file_size = atoi(file_size_start);
        char *data = malloc(file_size + 1);
        if (data == NULL) {
            printf("Error allocating memory.\n");
            break;
        }

        memset(data, '\0', file_size + 1);

        strncat(data, data_start, file_size);

        file_t *new_file = malloc(sizeof(file_t));
        if (new_file == NULL) {
            printf("Error allocating memory.\n");
            break;
        }

        new_file->file_name = strdup(file_name_start);
        new_file->file_size = file_size;
        new_file->data = data;

        files = realloc(files, sizeof(file_t) * ++num_files);
        if (files == NULL) {
            printf("Error reallocating memory.\n");
            break;
        }

        files[num_files - 1] = *new_file;
    }

    printf("Found %d files:\n", num_files);

    for (int i = 0; i < num_files; i++) {
        printf("%s (%d bytes)\n", files[i].file_name, files[i].file_size);
        printf("%s\n", files[i].data);
    }

    free(files);
    close(device);

    return 0;
}