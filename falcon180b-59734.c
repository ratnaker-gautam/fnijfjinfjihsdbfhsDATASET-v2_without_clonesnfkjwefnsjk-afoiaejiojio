//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_SIZE (100 * 1024 * 1024) // 100 MB

typedef struct {
    char *name;
    char *signature;
    int length;
} Virus;

Virus viruses[] = {
    { "EICAR", "X5O!P%@AP[4\\PZX54(P^)7CC)7}$EICAR-STANDARD-ANTIVIRUS-TEST-FILE!$H+H*", 68 },
    { "WannaCry", "fc48c0b6c7d1dbd0d7c9a0b1e8b6e4c1d2d8f9e5b2c1c2", 32 }
};

int num_viruses = sizeof(viruses) / sizeof(Virus);

char buffer[MAX_FILE_SIZE];

int read_file(FILE *fp, char *buffer) {
    int bytes_read = 0;
    while ((bytes_read < MAX_FILE_SIZE) && (fread(buffer + bytes_read, 1, MAX_FILE_SIZE - bytes_read, fp) == 1)) {
        bytes_read += 1;
    }
    buffer[bytes_read] = '\0';
    return bytes_read;
}

int scan_file(FILE *fp, Virus *viruses) {
    int i;
    char *p;
    int file_size = read_file(fp, buffer);
    if (file_size == 0) {
        return 0;
    }
    for (i = 0; i < num_viruses; i++) {
        p = strstr(buffer, viruses[i].signature);
        while (p!= NULL) {
            if ((p - buffer >= 0) && (p - buffer < file_size)) {
                printf("Virus found: %s\n", viruses[i].name);
                return 1;
            }
            p = strstr(p + 1, viruses[i].signature);
        }
    }
    return 0;
}

int main(int argc, char *argv[]) {
    int i;
    if (argc < 2) {
        printf("Usage: %s <file>\n", argv[0]);
        return 1;
    }
    FILE *fp = fopen(argv[1], "rb");
    if (fp == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }
    int result = scan_file(fp, viruses);
    if (result == 0) {
        printf("No virus found.\n");
    }
    fclose(fp);
    return 0;
}