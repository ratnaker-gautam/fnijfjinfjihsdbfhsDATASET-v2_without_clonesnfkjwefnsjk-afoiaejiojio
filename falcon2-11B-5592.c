//Falcon2-11B DATASET v1.0 Category: RAM usage monitor ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <dirent.h>
#include <sys/wait.h>

#define BUF_SIZE 256

void get_ram_usage() {
    FILE *fp;
    char buf[BUF_SIZE];

    fp = popen("free", "r");
    if (fp == NULL) {
        printf("Error opening file.\n");
        return;
    }

    while (!feof(fp)) {
        if (fgets(buf, BUF_SIZE, fp)!= NULL) {
            printf("%s\n", buf);
        }
    }

    pclose(fp);
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <path>\n", argv[0]);
        return 1;
    }

    char *path = argv[1];

    DIR *dir;
    struct dirent *entry;

    if ((dir = opendir(path)) == NULL) {
        printf("Error opening directory.\n");
        return 1;
    }

    while ((entry = readdir(dir))!= NULL) {
        char *filename = entry->d_name;
        struct stat st;

        if (stat(filename, &st)!= 0) {
            printf("Error getting file size.\n");
            continue;
        }

        if (S_ISDIR(st.st_mode)) {
            char buf[BUF_SIZE];
            printf("%s: ", filename);

            get_ram_usage();
        } else {
            printf("%s\n", filename);
        }
    }

    closedir(dir);

    return 0;
}