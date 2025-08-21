//Falcon-180B DATASET v1.0 Category: File Synchronizer ; Style: Donald Knuth
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>
#include<sys/stat.h>
#include<fcntl.h>
#include<dirent.h>

#define BUF_SIZE 1024

typedef struct {
    char src_file[1024];
    char dst_file[1024];
    char op;
} File_t;

void sync_dir(char *src_dir, char *dst_dir) {
    DIR *dir;
    struct dirent *ent;
    char src_path[1024], dst_path[1024];

    dir = opendir(src_dir);
    if (dir == NULL) {
        printf("Error: %s is not a directory\n", src_dir);
        exit(1);
    }

    while ((ent = readdir(dir))!= NULL) {
        if (ent->d_type == DT_DIR) {
            sprintf(dst_path, "%s/%s", dst_dir, ent->d_name);
            mkdir(dst_path, 0777);
        } else {
            sprintf(src_path, "%s/%s", src_dir, ent->d_name);
            sprintf(dst_path, "%s/%s", dst_dir, ent->d_name);
            sync_file(src_path, dst_path);
        }
    }

    closedir(dir);
}

void sync_file(char *src_file, char *dst_file) {
    FILE *src, *dst;
    char buf[BUF_SIZE];
    struct stat st;

    src = fopen(src_file, "r");
    if (src == NULL) {
        printf("Error: %s does not exist\n", src_file);
        exit(1);
    }

    dst = fopen(dst_file, "w");
    if (dst == NULL) {
        printf("Error: %s could not be created\n", dst_file);
        exit(1);
    }

    fstat(fileno(src), &st);
    if (S_ISDIR(st.st_mode)) {
        fclose(src);
        fclose(dst);
        return;
    }

    while (fgets(buf, BUF_SIZE, src)!= NULL) {
        fputs(buf, dst);
    }

    fclose(src);
    fclose(dst);
}

int main(int argc, char *argv[]) {
    if (argc!= 4) {
        printf("Usage: %s <source_directory> <destination_directory> <operation>\n", argv[0]);
        return 1;
    }

    sync_dir(argv[1], argv[2]);

    return 0;
}