//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 4

struct metadata {
    char *filename;
    int filesize;
    char *mimetype;
};

void *extract_metadata(void *arg) {
    struct metadata *meta = (struct metadata *) arg;
    FILE *file = fopen(meta->filename, "rb");
    if (file == NULL) {
        printf("Error opening file %s\n", meta->filename);
        exit(1);
    }
    fseek(file, 0, SEEK_END);
    meta->filesize = ftell(file);
    rewind(file);
    char buffer[1024];
    while (fgets(buffer, sizeof(buffer), file)!= NULL) {
        if (strstr(buffer, "Content-Type:")!= NULL) {
            char *type = strtok(buffer, ":");
            meta->mimetype = strdup(type);
            break;
        }
    }
    fclose(file);
    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    struct metadata metas[NUM_THREADS];

    for (int i = 0; i < NUM_THREADS; i++) {
        metas[i].filename = (char *) malloc(256 * sizeof(char));
        sprintf(metas[i].filename, "file%d.txt", i);
        metas[i].filesize = 0;
        metas[i].mimetype = NULL;
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, extract_metadata, &metas[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        printf("File %s is %d bytes and has mimetype %s\n", metas[i].filename, metas[i].filesize, metas[i].mimetype);
        free(metas[i].filename);
        free(metas[i].mimetype);
    }

    return 0;
}