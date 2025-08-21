//GEMINI-pro DATASET v1.0 Category: Antivirus scanner ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_VIRUSES 1000
#define MAX_VIRUS_SIG 100

typedef struct {
    char *name;
    char *signature;
} virus;

virus viruses[MAX_VIRUSES];
int num_viruses = 0;

void load_viruses() {
    FILE *f = fopen("viruses.txt", "r");
    if (f == NULL) {
        perror("fopen");
        exit(1);
    }

    char line[1024];
    while (fgets(line, sizeof(line), f)) {
        if (line[0] == '#') {
            continue;
        }

        char *name = strtok(line, ",");
        char *signature = strtok(NULL, ",");

        if (name == NULL || signature == NULL) {
            continue;
        }

        viruses[num_viruses].name = strdup(name);
        viruses[num_viruses].signature = strdup(signature);

        num_viruses++;
    }

    fclose(f);
}

int scan_file(char *filename) {
    int fd = open(filename, O_RDONLY);
    if (fd == -1) {
        perror("open");
        return -1;
    }

    struct stat st;
    if (fstat(fd, &st) == -1) {
        perror("fstat");
        close(fd);
        return -1;
    }

    char *buf = malloc(st.st_size);
    if (buf == NULL) {
        perror("malloc");
        close(fd);
        return -1;
    }

    if (read(fd, buf, st.st_size) != st.st_size) {
        perror("read");
        close(fd);
        free(buf);
        return -1;
    }

    close(fd);

    int i;
    for (i = 0; i < num_viruses; i++) {
        char *ptr = strstr(buf, viruses[i].signature);
        if (ptr != NULL) {
            printf("File %s is infected with %s\n", filename, viruses[i].name);
            free(buf);
            return 1;
        }
    }

    free(buf);
    return 0;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    load_viruses();

    int i;
    for (i = 1; i < argc; i++) {
        if (scan_file(argv[i]) == 1) {
            return 1;
        }
    }

    return 0;
}