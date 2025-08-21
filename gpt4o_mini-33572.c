//GPT-4o-mini DATASET v1.0 Category: File handling ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>
#include <unistd.h>

#define MAX_READ_LINES 100
#define BUFFER_SIZE 256

// Structure to hold parameters for reading threads
typedef struct {
    FILE *file;
    int id;
} ThreadData;

// Function to read lines from a file
void *readFile(void *arg) {
    ThreadData *data = (ThreadData *)arg;
    char line[BUFFER_SIZE];
    printf("Thread %d started reading file:\n", data->id);
    
    while (fgets(line, sizeof(line), data->file)) {
        printf("Thread %d read: %s", data->id, line);
        fflush(stdout); // Ensure immediate output
        sleep(1); // Simulating delay in reading
    }
    
    fclose(data->file);
    printf("Thread %d finished reading the file.\n", data->id);
    return NULL;
}

// Function to write entries to a file
void *writeFile(void *filename) {
    char entry[BUFFER_SIZE];
    FILE *file = fopen((char *)filename, "a");
    
    if (file == NULL) {
        perror("Error opening file for writing");
        return NULL;
    }
    
    printf("Write thread started. Type 'exit' to quit.\n");
    while (1) {
        printf("Enter text to write to file: ");
        fgets(entry, sizeof(entry), stdin);
        entry[strcspn(entry, "\n")] = 0; // Remove newline character

        if (strcmp(entry, "exit") == 0) {
            printf("Exiting write thread.\n");
            break;
        }
        
        fprintf(file, "%s\n", entry);
        fflush(file); // Ensure immediate writing
    }
    
    fclose(file);
    return NULL;
}

int main(int argc, char *argv[]) {
    if (argc < 3) {
        fprintf(stderr, "Usage: %s <filename_to_read> <filename_to_write>\n", argv[0]);
        return EXIT_FAILURE;
    }

    pthread_t readThread;
    pthread_t writeThread;
    ThreadData readData;

    // Open the file for reading
    readData.file = fopen(argv[1], "r");
    if (readData.file == NULL) {
        perror("Error opening file for reading");
        return EXIT_FAILURE;
    }
    readData.id = 1;

    // Create a thread for reading the file
    pthread_create(&readThread, NULL, readFile, (void *)&readData);

    // Create a thread for writing to the file
    pthread_create(&writeThread, NULL, writeFile, (void *)argv[2]);

    // Wait for both threads to finish
    pthread_join(readThread, NULL);
    pthread_join(writeThread, NULL);

    printf("Both threads have completed execution.\n");
    return EXIT_SUCCESS;
}