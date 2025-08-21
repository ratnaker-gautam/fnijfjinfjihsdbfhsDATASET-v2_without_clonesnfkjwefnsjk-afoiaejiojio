//Falcon2-11B DATASET v1.0 Category: File Synchronizer ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

int main(int argc, char *argv[]) {
    if (argc!= 3) {
        fprintf(stderr, "Usage: %s source destination\n", argv[0]);
        exit(1);
    }

    char *source = argv[1];
    char *destination = argv[2];

    DIR *src_dir = opendir(source);
    if (src_dir == NULL) {
        perror("opendir");
        exit(1);
    }

    struct dirent *entry;
    while ((entry = readdir(src_dir))!= NULL) {
        char src_path[PATH_MAX];
        snprintf(src_path, sizeof(src_path), "%s/%s", source, entry->d_name);

        struct stat st;
        if (stat(src_path, &st) == 0) {
            if (S_ISREG(st.st_mode)) {
                char dst_path[PATH_MAX];
                snprintf(dst_path, sizeof(dst_path), "%s/%s", destination, entry->d_name);

                if (stat(dst_path, &st) == 0) {
                    if (st.st_size == st.st_size) {
                        // Files are the same, no need to copy
                    } else {
                        FILE *src_file = fopen(src_path, "r");
                        FILE *dst_file = fopen(dst_path, "w");
                        if (src_file && dst_file) {
                            fseek(src_file, 0, SEEK_END);
                            size_t src_size = ftell(src_file);
                            rewind(src_file);
                            fwrite(src_file, 1, src_size, dst_file);
                            fclose(src_file);
                            fclose(dst_file);
                        }
                    }
                } else {
                    printf("File %s does not exist in destination directory\n", dst_path);
                }
            } else {
                printf("Directory %s is not a regular file\n", src_path);
            }
        } else {
            printf("Error accessing source file %s\n", src_path);
        }
    }

    closedir(src_dir);

    return 0;
}