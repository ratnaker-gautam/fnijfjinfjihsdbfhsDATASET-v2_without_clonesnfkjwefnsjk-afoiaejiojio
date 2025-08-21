//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define VIRUS_SIGNATURE "I am a virus!"
#define FILE_BUFFER_SIZE 1024

int is_infected(char *buffer);

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "rb");
    if (file == NULL) {
        printf("Error: Could not open file '%s'.\n", argv[1]);
        return 1;
    }

    char buffer[FILE_BUFFER_SIZE];
    int bytes_read;
    while ((bytes_read = fread(buffer, 1, FILE_BUFFER_SIZE, file)) > 0) {
        if (is_infected(buffer)) {
            printf("Virus found in file '%s'.\n", argv[1]);
            fclose(file);
            return 1;
        }
    }

    fclose(file);
    printf("No virus found in file '%s'.\n", argv[1]);
    return 0;
}

int is_infected(char *buffer) {
    int i, j;
    for (i = 0; i < strlen(buffer) - strlen(VIRUS_SIGNATURE); i++) {
        for (j = 0; j < strlen(VIRUS_SIGNATURE); j++) {
            if (buffer[i + j]!= VIRUS_SIGNATURE[j]) {
                break;
            }
        }
        if (j == strlen(VIRUS_SIGNATURE)) {
            return 1;
        }
    }
    return 0;
}