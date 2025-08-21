//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define TRUE 1
#define FALSE 0
#define MAX_FILE_SIZE 1024*1024*10 //10MB

#define VIRUS_SIG1 0x5A4D //ZM
#define VIRUS_SIG2 0x4D5A //MZ

typedef struct {
    char name[100];
    unsigned int size;
    unsigned char *data;
} File;

int is_virus(unsigned char *data, unsigned int size) {
    if (size < 2) return FALSE;

    if (data[0] == VIRUS_SIG1 && data[1] == VIRUS_SIG2)
        return TRUE;

    return FALSE;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <file>\n", argv[0]);
        return 1;
    }

    FILE *fp;
    unsigned char buffer[MAX_FILE_SIZE];
    File file;

    fp = fopen(argv[1], "rb");
    if (!fp) {
        printf("Error opening file.\n");
        return 1;
    }

    fseek(fp, 0, SEEK_END);
    file.size = ftell(fp);
    fseek(fp, 0, SEEK_SET);

    if (file.size > MAX_FILE_SIZE) {
        printf("File is too large.\n");
        fclose(fp);
        return 1;
    }

    file.data = malloc(file.size);
    if (!file.data) {
        printf("Memory error.\n");
        fclose(fp);
        return 1;
    }

    fread(file.data, 1, file.size, fp);
    fclose(fp);

    if (is_virus(file.data, file.size)) {
        printf("Virus detected in %s.\n", argv[1]);
    } else {
        printf("No virus detected in %s.\n", argv[1]);
    }

    free(file.data);
    return 0;
}