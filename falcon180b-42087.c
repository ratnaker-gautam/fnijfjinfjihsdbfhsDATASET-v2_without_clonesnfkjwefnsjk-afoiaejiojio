//Falcon-180B DATASET v1.0 Category: File Synchronizer ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>
#include <pthread.h>

#define MAX_FILES 1000
#define BUFFER_SIZE 1024

typedef struct {
    char source[256];
    char dest[256];
} file_pair_t;

file_pair_t file_pairs[MAX_FILES];
int num_files = 0;

void *sync_thread(void *param) {
    int i;
    for (i = 0; i < num_files; i++) {
        sync_file(file_pairs[i].source, file_pairs[i].dest);
    }
    return NULL;
}

void sync_file(char *source, char *dest) {
    FILE *fp_src, *fp_dest;
    char buffer[BUFFER_SIZE];
    int bytes_read;

    fp_src = fopen(source, "rb");
    if (fp_src == NULL) {
        printf("Error opening source file %s\n", source);
        return;
    }

    fp_dest = fopen(dest, "wb");
    if (fp_dest == NULL) {
        printf("Error opening destination file %s\n", dest);
        fclose(fp_src);
        return;
    }

    while ((bytes_read = fread(buffer, 1, BUFFER_SIZE, fp_src)) > 0) {
        fwrite(buffer, 1, bytes_read, fp_dest);
    }

    fclose(fp_src);
    fclose(fp_dest);
}

void add_file_pair(char *source, char *dest) {
    if (num_files >= MAX_FILES) {
        printf("Maximum number of file pairs reached\n");
        return;
    }

    strcpy(file_pairs[num_files].source, source);
    strcpy(file_pairs[num_files].dest, dest);
    num_files++;
}

int main(int argc, char *argv[]) {
    int i;
    pthread_t thread_id;

    if (argc < 3) {
        printf("Usage: %s source_folder destination_folder\n", argv[0]);
        return 1;
    }

    strcpy(file_pairs[0].source, argv[1]);
    strcpy(file_pairs[0].dest, argv[2]);
    num_files = 1;

    pthread_create(&thread_id, NULL, sync_thread, NULL);

    while (num_files > 0) {
        sleep(1);
    }

    return 0;
}