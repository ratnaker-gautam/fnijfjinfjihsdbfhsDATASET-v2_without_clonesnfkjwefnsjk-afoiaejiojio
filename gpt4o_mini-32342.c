//GPT-4o-mini DATASET v1.0 Category: Digital Watermarking ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_FILES 10
#define MAX_FILENAME_LENGTH 100
#define WATERMARK "WATERMARK"

typedef struct {
    char filename[MAX_FILENAME_LENGTH];
    int id;
} FileTask;

void *embed_watermark(void *arg) {
    FileTask *task = (FileTask *)arg;
    char output_filename[MAX_FILENAME_LENGTH];
    snprintf(output_filename, sizeof(output_filename), "watermarked_%d_%s", task->id, task->filename);

    // Simulate the watermarking process
    printf("Embedding watermark in file: %s - Output: %s\n", task->filename, output_filename);
    // In a real implementation, you would perform actual image/audio processing here.
    sleep(1);  // simulating time taken to embed watermark

    printf("Watermark embedded in %s successfully!\n", output_filename);
    return NULL;
}

void *process_file(void *arg) {
    int id = *(int *)arg;
    char filename[MAX_FILENAME_LENGTH];

    // Simulating file selection
    snprintf(filename, sizeof(filename), "input_file_%d.txt", id);
    FileTask task;
    snprintf(task.filename, sizeof(task.filename), "%s", filename);
    task.id = id;

    embed_watermark(&task);
    return NULL;
}

int main() {
    pthread_t threads[MAX_FILES];
    int file_ids[MAX_FILES];
    
    printf("Digital Watermarking Process Started.\n");
    
    for (int i = 0; i < MAX_FILES; i++) {
        file_ids[i] = i + 1;
        if (pthread_create(&threads[i], NULL, process_file, &file_ids[i]) != 0) {
            fprintf(stderr, "Error creating thread for file %d\n", i + 1);
            return 1;
        }
    }

    for (int i = 0; i < MAX_FILES; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("All files processed successfully.\n");
    return 0;
}