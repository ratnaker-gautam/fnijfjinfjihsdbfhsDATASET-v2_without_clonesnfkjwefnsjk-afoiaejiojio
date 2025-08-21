//Falcon-180B DATASET v1.0 Category: File Synchronizer ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

#define MAX_PATH_LEN 1024

typedef struct {
    char path[MAX_PATH_LEN];
    time_t mtime;
} FileInfo;

void sync_files(const char* dir1, const char* dir2) {
    DIR* d1 = opendir(dir1);
    DIR* d2 = opendir(dir2);
    if (!d1 ||!d2) {
        fprintf(stderr, "Error: could not open directory.\n");
        exit(1);
    }
    struct dirent* ent1;
    struct dirent* ent2;
    while ((ent1 = readdir(d1))!= NULL) {
        char path1[MAX_PATH_LEN];
        sprintf(path1, "%s/%s", dir1, ent1->d_name);
        while ((ent2 = readdir(d2))!= NULL) {
            char path2[MAX_PATH_LEN];
            sprintf(path2, "%s/%s", dir2, ent2->d_name);
            if (strcmp(path1, path2) == 0) {
                struct stat st1, st2;
                stat(path1, &st1);
                stat(path2, &st2);
                if (st1.st_mtime > st2.st_mtime) {
                    copy_file(path1, path2);
                } else if (st1.st_mtime < st2.st_mtime) {
                    copy_file(path2, path1);
                }
            }
        }
    }
    closedir(d1);
    closedir(d2);
}

void copy_file(const char* src, const char* dest) {
    FILE* in = fopen(src, "rb");
    FILE* out = fopen(dest, "wb");
    if (!in ||!out) {
        fprintf(stderr, "Error: could not open file.\n");
        exit(1);
    }
    char buf[4096];
    while (fread(buf, 1, sizeof(buf), in) > 0) {
        fwrite(buf, 1, sizeof(buf), out);
    }
    fclose(in);
    fclose(out);
}

int main(int argc, char** argv) {
    if (argc!= 3) {
        fprintf(stderr, "Usage: %s dir1 dir2\n", argv[0]);
        exit(1);
    }
    sync_files(argv[1], argv[2]);
    return 0;
}