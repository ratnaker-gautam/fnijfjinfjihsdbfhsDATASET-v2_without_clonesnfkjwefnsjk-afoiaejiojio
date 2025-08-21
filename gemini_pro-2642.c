//GEMINI-pro DATASET v1.0 Category: File Synchronizer ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <dirent.h>

typedef struct file_info {
    char *name;
    struct stat stat;
} file_info_t;

int compare_files(const void *a, const void *b) {
    file_info_t *fa = (file_info_t *)a;
    file_info_t *fb = (file_info_t *)b;
    return strcmp(fa->name, fb->name);
}

int main(int argc, char **argv) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <src dir> <dst dir>\n", argv[0]);
        return EXIT_FAILURE;
    }

    char *src_dir = argv[1];
    char *dst_dir = argv[2];

    DIR *src_dirp = opendir(src_dir);
    if (src_dirp == NULL) {
        perror("opendir(src_dir)");
        return EXIT_FAILURE;
    }

    DIR *dst_dirp = opendir(dst_dir);
    if (dst_dirp == NULL) {
        perror("opendir(dst_dir)");
        return EXIT_FAILURE;
    }

    int src_count = 0;
    int dst_count = 0;
    while (1) {
        struct dirent *src_ent = readdir(src_dirp);
        if (src_ent == NULL) {
            break;
        }
        if (strcmp(src_ent->d_name, ".") == 0 || strcmp(src_ent->d_name, "..") == 0) {
            continue;
        }
        src_count++;
    }

    while (1) {
        struct dirent *dst_ent = readdir(dst_dirp);
        if (dst_ent == NULL) {
            break;
        }
        if (strcmp(dst_ent->d_name, ".") == 0 || strcmp(dst_ent->d_name, "..") == 0) {
            continue;
        }
        dst_count++;
    }

    rewinddir(src_dirp);
    rewinddir(dst_dirp);

    file_info_t *src_files = malloc(sizeof(file_info_t) * src_count);
    file_info_t *dst_files = malloc(sizeof(file_info_t) * dst_count);

    int src_index = 0;
    int dst_index = 0;
    while (1) {
        struct dirent *src_ent = readdir(src_dirp);
        if (src_ent == NULL) {
            break;
        }
        if (strcmp(src_ent->d_name, ".") == 0 || strcmp(src_ent->d_name, "..") == 0) {
            continue;
        }
        char *src_path = malloc(strlen(src_dir) + strlen(src_ent->d_name) + 2);
        sprintf(src_path, "%s/%s", src_dir, src_ent->d_name);
        stat(src_path, &src_files[src_index].stat);
        src_files[src_index].name = src_ent->d_name;
        src_index++;
    }

    while (1) {
        struct dirent *dst_ent = readdir(dst_dirp);
        if (dst_ent == NULL) {
            break;
        }
        if (strcmp(dst_ent->d_name, ".") == 0 || strcmp(dst_ent->d_name, "..") == 0) {
            continue;
        }
        char *dst_path = malloc(strlen(dst_dir) + strlen(dst_ent->d_name) + 2);
        sprintf(dst_path, "%s/%s", dst_dir, dst_ent->d_name);
        stat(dst_path, &dst_files[dst_index].stat);
        dst_files[dst_index].name = dst_ent->d_name;
        dst_index++;
    }

    qsort(src_files, src_count, sizeof(file_info_t), compare_files);
    qsort(dst_files, dst_count, sizeof(file_info_t), compare_files);

    int i = 0;
    int j = 0;
    while (i < src_count && j < dst_count) {
        int cmp = strcmp(src_files[i].name, dst_files[j].name);
        if (cmp == 0) {
            if (src_files[i].stat.st_mtime > dst_files[j].stat.st_mtime) {
                char *src_path = malloc(strlen(src_dir) + strlen(src_files[i].name) + 2);
                sprintf(src_path, "%s/%s", src_dir, src_files[i].name);
                char *dst_path = malloc(strlen(dst_dir) + strlen(dst_files[j].name) + 2);
                sprintf(dst_path, "%s/%s", dst_dir, dst_files[j].name);
                rename(src_path, dst_path);
            }
            i++;
            j++;
        } else if (cmp < 0) {
            char *src_path = malloc(strlen(src_dir) + strlen(src_files[i].name) + 2);
            sprintf(src_path, "%s/%s", src_dir, src_files[i].name);
            char *dst_path = malloc(strlen(dst_dir) + strlen(src_files[i].name) + 2);
            sprintf(dst_path, "%s/%s", dst_dir, src_files[i].name);
            copyfile(src_path, dst_path);
            i++;
        } else {
            char *src_path = malloc(strlen(src_dir) + strlen(dst_files[j].name) + 2);
            sprintf(src_path, "%s/%s", src_dir, dst_files[j].name);
            unlink(src_path);
            j++;
        }
    }

    while (i < src_count) {
        char *src_path = malloc(strlen(src_dir) + strlen(src_files[i].name) + 2);
        sprintf(src_path, "%s/%s", src_dir, src_files[i].name);
        char *dst_path = malloc(strlen(dst_dir) + strlen(src_files[i].name) + 2);
        sprintf(dst_path, "%s/%s", dst_dir, src_files[i].name);
        copyfile(src_path, dst_path);
        i++;
    }

    while (j < dst_count) {
        char *src_path = malloc(strlen(src_dir) + strlen(dst_files[j].name) + 2);
        sprintf(src_path, "%s/%s", src_dir, dst_files[j].name);
        unlink(src_path);
        j++;
    }

    free(src_files);
    free(dst_files);

    closedir(src_dirp);
    closedir(dst_dirp);

    return EXIT_SUCCESS;
}

void copyfile(char *src_path, char *dst_path) {
    int fd_src = open(src_path, O_RDONLY);
    if (fd_src < 0) {
        perror("open(src_path)");
        return;
    }

    int fd_dst = open(dst_path, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd_dst < 0) {
        perror("open(dst_path)");
        return;
    }

    char buffer[4096];
    ssize_t read_size;
    while ((read_size = read(fd_src, buffer, sizeof(buffer))) > 0) {
        write(fd_dst, buffer, read_size);
    }

    close(fd_src);
    close(fd_dst);
}