//Falcon-180B DATASET v1.0 Category: Disk space analyzer ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/statvfs.h>
#include <pthread.h>

#define MAX_THREADS 10
#define MAX_DIR_DEPTH 10000

struct dirent_t {
    char d_name[256];
    int d_type;
};

struct dir_info_t {
    char path[MAX_DIR_DEPTH];
    struct dirent_t dirent;
};

typedef struct dir_info_t dir_info_t;

void *thread_func(void *param) {
    dir_info_t *info = (dir_info_t *) param;
    DIR *dir = opendir(info->path);
    if (dir == NULL) {
        return NULL;
    }

    while ((readdir(dir))!= NULL) {
        if (info->dirent.d_type == DT_DIR) {
            if (info->dirent.d_name[0]!= '.') {
                char sub_path[MAX_DIR_DEPTH];
                strcpy(sub_path, info->path);
                strcat(sub_path, "/");
                strcat(sub_path, info->dirent.d_name);
                pthread_t tid;
                pthread_create(&tid, NULL, thread_func, (void *) &sub_path);
            }
        }
        else {
            printf("%s\n", info->dirent.d_name);
        }
    }

    closedir(dir);
    return NULL;
}

void analyze_dir(char *path) {
    dir_info_t info;
    strcpy(info.path, path);
    info.dirent.d_type = DT_DIR;

    pthread_t threads[MAX_THREADS];
    int num_threads = 0;

    pthread_t main_thread;
    pthread_create(&main_thread, NULL, thread_func, (void *) &info);

    while (num_threads < MAX_THREADS) {
        pthread_join(threads[num_threads], NULL);
        num_threads++;
    }
}

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s [directory]\n", argv[0]);
        return 1;
    }

    analyze_dir(argv[1]);

    return 0;
}