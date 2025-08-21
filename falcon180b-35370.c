//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_FILE_SIZE (1024*1024*10) // 10MB

typedef struct {
    char *name;
    unsigned char *data;
    size_t size;
} File;

int is_infected(unsigned char *data, size_t size) {
    if (size < 2) {
        return 0;
    }

    if (data[0] == 'M' && data[1] == 'Z') {
        printf("Found virus signature in file!\n");
        return 1;
    }

    return 0;
}

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <file>\n", argv[0]);
        return 1;
    }

    File file = {0};

    file.name = argv[1];
    file.data = NULL;
    file.size = 0;

    FILE *fp = fopen(file.name, "rb");
    if (!fp) {
        printf("Error opening file: %s\n", file.name);
        return 1;
    }

    fseek(fp, 0, SEEK_END);
    file.size = ftell(fp);

    if (file.size > MAX_FILE_SIZE) {
        printf("File is too large to scan.\n");
        fclose(fp);
        return 1;
    }

    rewind(fp);
    file.data = malloc(file.size);
    if (!file.data) {
        printf("Memory error.\n");
        fclose(fp);
        return 1;
    }

    fread(file.data, file.size, 1, fp);
    fclose(fp);

    int infected = is_infected(file.data, file.size);

    if (infected) {
        printf("File is infected with a virus!\n");
    } else {
        printf("File is clean.\n");
    }

    free(file.data);
    return 0;
}