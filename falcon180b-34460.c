//Falcon-180B DATASET v1.0 Category: Checksum Calculator ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define HASH_LENGTH 32
#define HASH_SEED 0xdeadbeef

int hash(char *str) {
    unsigned int hash = HASH_SEED;
    int i = 0;
    while (str[i]) {
        hash ^= toupper(str[i]) * i++;
    }
    return hash % HASH_LENGTH;
}

void checksum(char *file_path) {
    FILE *fp;
    char line[MAX_LINE_LENGTH];
    int line_num = 0;
    int total_chars = 0;
    int total_lines = 0;
    int hash_value;

    fp = fopen(file_path, "r");
    if (fp == NULL) {
        printf("Error: Unable to open file %s\n", file_path);
        exit(1);
    }

    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        total_chars += strlen(line);
        total_lines++;
        hash_value = hash(line);
        printf("%d %d %s\n", total_chars, total_lines, line);
    }

    fclose(fp);
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <file_path>\n", argv[0]);
        exit(1);
    }

    checksum(argv[1]);

    return 0;
}