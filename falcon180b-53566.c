//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 4
#define BUFFER_SIZE 1024

typedef struct {
    char *filename;
    FILE *fp;
} file_t;

void *scan_file(void *arg) {
    file_t *file = (file_t *) arg;
    char buffer[BUFFER_SIZE];
    int found_virus = 0;

    while (fgets(buffer, BUFFER_SIZE, file->fp)!= NULL) {
        if (strstr(buffer, "virus")!= NULL) {
            found_virus = 1;
            break;
        }
    }

    if (found_virus) {
        printf("Virus found in file: %s\n", file->filename);
    } else {
        printf("No virus found in file: %s\n", file->filename);
    }

    fclose(file->fp);
    free(file);
    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    file_t files[NUM_THREADS];

    int i;
    for (i = 0; i < NUM_THREADS; i++) {
        files[i].filename = (char *) malloc(20);
        sprintf(files[i].filename, "file_%d.txt", i);
        files[i].fp = fopen(files[i].filename, "w");
        fclose(files[i].fp);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, scan_file, &files[i]);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}