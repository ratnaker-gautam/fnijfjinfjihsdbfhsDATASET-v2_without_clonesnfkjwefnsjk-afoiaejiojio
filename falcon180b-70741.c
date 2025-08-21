//Falcon-180B DATASET v1.0 Category: File Backup System ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>
#include <sys/stat.h>
#include <time.h>

#define MAX_FILES 100
#define THREADS_NUM 5

typedef struct {
    char filename[100];
    time_t mtime;
} file_t;

file_t files[MAX_FILES];
int num_files = 0;

void *backup_thread(void *arg) {
    int i;
    for (i = 0; i < num_files; i++) {
        struct stat st;
        if (stat(files[i].filename, &st) == -1) {
            printf("Error: File %s does not exist.\n", files[i].filename);
        } else {
            if (st.st_mtime > files[i].mtime) {
                printf("Backing up file: %s\n", files[i].filename);
                // Backup code here
            }
        }
    }
}

void add_file(char *filename) {
    if (num_files >= MAX_FILES) {
        printf("Error: Maximum number of files reached.\n");
        return;
    }

    struct stat st;
    if (stat(filename, &st) == -1) {
        printf("Error: File %s does not exist.\n", filename);
        return;
    }

    files[num_files].filename[0] = '\0';
    strncpy(files[num_files].filename, filename, 99);
    files[num_files].mtime = st.st_mtime;
    num_files++;
}

int main() {
    pthread_t threads[THREADS_NUM];

    int i;
    for (i = 0; i < THREADS_NUM; i++) {
        pthread_create(&threads[i], NULL, backup_thread, NULL);
    }

    for (i = 0; i < THREADS_NUM; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}