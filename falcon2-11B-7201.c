//Falcon2-11B DATASET v1.0 Category: File Synchronizer ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <dirent.h>
#include <unistd.h>
#include <pthread.h>

#define MAX_DIRECTORY_DEPTH 10
#define MAX_FILE_SIZE 10000000 // 10 MB
#define THREAD_COUNT 4

typedef struct {
    char name[256];
    char path[512];
} FileInfo;

typedef struct {
    int dir_depth;
    int thread_id;
    char *current_dir;
} DirectoryInfo;

void* compare_file_info(void* arg) {
    DirectoryInfo* info = (DirectoryInfo*)arg;
    struct dirent* entry;
    struct stat st;

    while ((entry = readdir(info->current_dir))!= NULL) {
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) {
            continue;
        }
        if (entry->d_type == DT_DIR) {
            snprintf(info->current_dir, sizeof(info->current_dir), "%s/%s", info->current_dir, entry->d_name);
            info->dir_depth++;
            pthread_create(&info->thread_id, NULL, compare_file_info, (void*)info);
        } else {
            if (stat(entry->d_name, &st) == 0) {
                if (st.st_size <= MAX_FILE_SIZE) {
                    FileInfo* file_info = (FileInfo*)malloc(sizeof(FileInfo));
                    strcpy(file_info->name, entry->d_name);
                    strcpy(file_info->path, info->current_dir);
                    if (strcmp(entry->d_name, ".")) {
                        printf("%s\n", file_info->name);
                    }
                    free(file_info);
                }
            }
        }
    }
    free(info);
    pthread_exit(NULL);
}

int main(int argc, char* argv[]) {
    DirectoryInfo* info = (DirectoryInfo*)malloc(sizeof(DirectoryInfo));
    info->dir_depth = 0;
    info->current_dir = NULL;

    pthread_t threads[THREAD_COUNT];
    pthread_attr_t attr;

    pthread_attr_init(&attr);
    pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED);

    for (int i = 0; i < THREAD_COUNT; i++) {
        pthread_create(&threads[i], &attr, compare_file_info, (void*)info);
    }

    for (int i = 0; i < THREAD_COUNT; i++) {
        pthread_join(threads[i], NULL);
    }

    free(info);

    return 0;
}