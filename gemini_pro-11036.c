//GEMINI-pro DATASET v1.0 Category: Antivirus scanner ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <dirent.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <sys/types.h>

#define MAX_SIGS 100
#define MAX_SIG_LEN 100

typedef struct {
    char *sig;
    int len;
    char *desc;
} sig_t;

sig_t sigs[MAX_SIGS];
int num_sigs = 0;

int load_sigs() {
    FILE *fp;
    char line[1024];
    char *sig, *len, *desc;

    fp = fopen("sigs.txt", "r");
    if (!fp) {
        perror("fopen");
        return -1;
    }

    while (fgets(line, sizeof(line), fp)) {
        if (line[0] == '#') {
            continue;
        }

        sig = strtok(line, ":");
        len = strtok(NULL, ":");
        desc = strtok(NULL, "\n");

        if (!sig || !len || !desc) {
            fprintf(stderr, "Invalid signature line: %s", line);
            continue;
        }

        sigs[num_sigs].sig = strdup(sig);
        sigs[num_sigs].len = atoi(len);
        sigs[num_sigs].desc = strdup(desc);

        num_sigs++;
    }

    fclose(fp);

    return 0;
}

int scan_file(const char *filename) {
    int fd;
    struct stat st;
    void *map;
    int i, j;

    fd = open(filename, O_RDONLY);
    if (fd < 0) {
        perror("open");
        return -1;
    }

    fstat(fd, &st);

    map = mmap(NULL, st.st_size, PROT_READ, MAP_PRIVATE, fd, 0);
    if (map == MAP_FAILED) {
        perror("mmap");
        return -1;
    }

    for (i = 0; i < st.st_size; i++) {
        for (j = 0; j < num_sigs; j++) {
            if (memcmp(map + i, sigs[j].sig, sigs[j].len) == 0) {
                printf("Found signature '%s' at offset %d in file '%s'\n", sigs[j].desc, i, filename);
            }
        }
    }

    munmap(map, st.st_size);
    close(fd);

    return 0;
}

int scan_dir(const char *dirname) {
    DIR *dir;
    struct dirent *ent;

    dir = opendir(dirname);
    if (!dir) {
        perror("opendir");
        return -1;
    }

    while ((ent = readdir(dir))) {
        if (strcmp(ent->d_name, ".") == 0 || strcmp(ent->d_name, "..") == 0) {
            continue;
        }

        if (ent->d_type == DT_DIR) {
            scan_dir(ent->d_name);
        } else {
            scan_file(ent->d_name);
        }
    }

    closedir(dir);

    return 0;
}

int main() {
    if (load_sigs() < 0) {
        return -1;
    }

    scan_dir(".");

    return 0;
}