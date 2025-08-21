//GPT-4o-mini DATASET v1.0 Category: Data recovery tool ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <fcntl.h>
#include <errno.h>

#define MAX_THREADS 5
#define SECTOR_SIZE 512
#define TOTAL_SECTORS 1024
#define RECOVERY_LOCATION "recovered_data.bin"

typedef struct {
    int thread_id;
    int start_sector;
    int end_sector;
    char *source_file;
} ThreadData;

void *recover_data(void *arg) {
    ThreadData *data = (ThreadData *)arg;
    FILE *source = fopen(data->source_file, "rb");
    if (!source) {
        perror("Failed to open source file");
        pthread_exit(NULL);
    }

    FILE *recovered = fopen(RECOVERY_LOCATION, "ab");
    if (!recovered) {
        perror("Failed to open recovery file");
        fclose(source);
        pthread_exit(NULL);
    }

    char buffer[SECTOR_SIZE];

    for (int i = data->start_sector; i < data->end_sector; i++) {
        fseek(source, i * SECTOR_SIZE, SEEK_SET);
        size_t bytes_read = fread(buffer, 1, SECTOR_SIZE, source);

        if (bytes_read != SECTOR_SIZE) {
            if (feof(source)) {
                printf("Thread %d: End of file reached at sector %d\n", data->thread_id, i);
                break;
            } else {
                perror("Error reading from source file");
                fclose(source);
                fclose(recovered);
                pthread_exit(NULL);
            }
        }

        fwrite(buffer, 1, bytes_read, recovered);
        printf("Thread %d: Recovered sector %d\n", data->thread_id, i);
    }

    fclose(source);
    fclose(recovered);
    pthread_exit(NULL);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <source_file_path>\n", argv[0]);
        return EXIT_FAILURE;
    }

    char *source_file = argv[1];
    pthread_t threads[MAX_THREADS];
    ThreadData thread_data[MAX_THREADS];

    // Initialize recovery file
    FILE *init_recovery = fopen(RECOVERY_LOCATION, "wb");
    if (init_recovery) {
        fclose(init_recovery);
    } else {
        perror("Failed to create recovery file");
        return EXIT_FAILURE;
    }

    int sectors_per_thread = TOTAL_SECTORS / MAX_THREADS;

    for (int i = 0; i < MAX_THREADS; i++) {
        thread_data[i].thread_id = i;
        thread_data[i].start_sector = i * sectors_per_thread;
        thread_data[i].end_sector = (i == MAX_THREADS - 1) ? TOTAL_SECTORS : (i + 1) * sectors_per_thread;
        thread_data[i].source_file = source_file;

        int rc = pthread_create(&threads[i], NULL, recover_data, (void *)&thread_data[i]);
        if (rc) {
            perror("Error creating thread");
            return EXIT_FAILURE;
        }
    }

    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Data recovery completed. Recovered data is saved in '%s'.\n", RECOVERY_LOCATION);
    return EXIT_SUCCESS;
}