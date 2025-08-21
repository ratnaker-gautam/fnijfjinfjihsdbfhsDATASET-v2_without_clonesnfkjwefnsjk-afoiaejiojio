//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define MAX_THREADS 10
#define MAX_FILE_SIZE 1000000 // 1MB

typedef struct {
    char filename[256];
    char *data;
    size_t size;
} file_metadata_t;

void *extract_metadata(void *arg) {
    file_metadata_t *metadata = (file_metadata_t *) arg;
    FILE *fp = fopen(metadata->filename, "rb");
    if (fp == NULL) {
        printf("Error opening file: %s\n", metadata->filename);
        exit(1);
    }

    fseek(fp, 0, SEEK_END);
    metadata->size = ftell(fp);
    rewind(fp);

    metadata->data = malloc(metadata->size + 1);
    if (metadata->data == NULL) {
        printf("Error allocating memory for file data\n");
        exit(1);
    }

    size_t bytes_read = fread(metadata->data, 1, metadata->size, fp);
    if (bytes_read!= metadata->size) {
        printf("Error reading file data\n");
        exit(1);
    }

    fclose(fp);
    metadata->data[metadata->size] = '\0'; // null terminate string

    return NULL;
}

int main() {
    pthread_t threads[MAX_THREADS];
    file_metadata_t metadata[MAX_THREADS];

    int num_files = 0;
    char input_buffer[256];
    while (fgets(input_buffer, 256, stdin)!= NULL) {
        if (num_files >= MAX_THREADS) {
            printf("Maximum number of files reached\n");
            break;
        }

        strcpy(metadata[num_files].filename, input_buffer);
        num_files++;
    }

    for (int i = 0; i < num_files; i++) {
        pthread_create(&threads[i], NULL, extract_metadata, &metadata[i]);
    }

    for (int i = 0; i < num_files; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}