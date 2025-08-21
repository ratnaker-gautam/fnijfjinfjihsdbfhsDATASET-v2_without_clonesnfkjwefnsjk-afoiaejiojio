//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_FILE_SIZE (1024 * 1024 * 10) // 10 MB

typedef struct {
    char *name;
    char *signature;
    size_t length;
} Virus;

Virus viruses[] = {
    {"MyDoom", "mydoom.exe", 74},
    {"Sasser", "sasser.exe", 69},
    {"ILOVEYOU", "love-letter-for-you.txt.vbs", 42},
    {NULL, NULL, 0}
};

int is_infected(FILE *file, Virus *virus) {
    unsigned char buffer[1024];
    size_t bytes_read;
    size_t i;

    rewind(file);

    while ((bytes_read = fread(buffer, 1, sizeof(buffer), file)) > 0) {
        for (i = 0; i < bytes_read - virus->length + 1; i++) {
            if (memcmp(buffer + i, virus->signature, virus->length) == 0) {
                return 1;
            }
        }
    }

    return 0;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <file>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "rb");

    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    size_t file_size = 0;

    if (fseek(file, 0, SEEK_END)!= 0) {
        printf("Error seeking to end of file.\n");
        fclose(file);
        return 1;
    }

    file_size = ftell(file);

    if (file_size == 0 || file_size > MAX_FILE_SIZE) {
        printf("File is too large or empty.\n");
        fclose(file);
        return 1;
    }

    rewind(file);

    int infected = 0;

    for (Virus *virus = viruses; virus->name!= NULL; virus++) {
        if (is_infected(file, virus)) {
            printf("File is infected with %s.\n", virus->name);
            infected = 1;
        }
    }

    if (!infected) {
        printf("File is clean.\n");
    }

    fclose(file);

    return 0;
}