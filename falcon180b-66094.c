//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>

#define BUFF_SIZE 1024
#define THREAD_COUNT 10

struct file_info {
    char filename[256];
    char metadata[1024];
};

void *metadata_extractor(void *arg) {
    char *filename = (char *) arg;
    char metadata[1024] = {0};
    FILE *fp;
    struct stat st;

    fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: could not open file %s\n", filename);
        return NULL;
    }

    if (fstat(fileno(fp), &st) == -1) {
        printf("Error: could not get file status\n");
        return NULL;
    }

    sprintf(metadata, "File size: %ld bytes\n", st.st_size);
    sprintf(metadata + strlen(metadata), "Last modified: %s\n", ctime(&st.st_mtime));

    fclose(fp);

    return metadata;
}

int main() {
    pthread_t threads[THREAD_COUNT];
    char *filenames[THREAD_COUNT] = {"file1.txt", "file2.txt", "file3.txt", "file4.txt", "file5.txt", "file6.txt", "file7.txt", "file8.txt", "file9.txt", "file10.txt"};
    int i;

    for (i = 0; i < THREAD_COUNT; i++) {
        pthread_create(&threads[i], NULL, metadata_extractor, filenames[i]);
    }

    for (i = 0; i < THREAD_COUNT; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}