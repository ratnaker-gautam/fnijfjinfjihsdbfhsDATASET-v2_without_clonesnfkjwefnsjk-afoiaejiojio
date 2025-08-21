//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SIZE 1024
#define VIRUS_SIZE 100

char virus[VIRUS_SIZE] = "Hello, I am a virus! ";

int is_virus(char* file_content) {
    int i = 0;
    while (i < strlen(file_content)) {
        if (strncmp(file_content + i, virus, strlen(virus)) == 0) {
            return 1;
        }
        i++;
    }
    return 0;
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE* file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open file %s\n", argv[1]);
        return 1;
    }

    char file_content[MAX_SIZE];
    int file_size = 0;
    char c;

    while ((c = fgetc(file))!= EOF) {
        if (file_size >= MAX_SIZE) {
            printf("Error: File %s is too large to scan\n", argv[1]);
            fclose(file);
            return 1;
        }

        if (isprint(c)) {
            file_content[file_size++] = tolower(c);
        }
    }

    fclose(file);

    if (is_virus(file_content)) {
        printf("Warning: File %s contains a virus!\n", argv[1]);
    } else {
        printf("File %s is clean.\n", argv[1]);
    }

    return 0;
}