//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_FILE_SIZE 1000000
#define MAX_VIRUS_SIZE 1000
#define MAX_VIRUS_COUNT 100

typedef struct {
    char name[100];
    unsigned char pattern[MAX_VIRUS_SIZE];
    int length;
} virus;

virus viruses[MAX_VIRUS_COUNT] = {{ "EICAR", {0x5A, 0x4D, 0x4F, 0x4D, 0x5A}, 5 }};
int virus_count = 1;

void read_file(FILE *file, unsigned char *buffer, int size) {
    int bytes_read = 0;
    while (bytes_read < size) {
        int result = fread(buffer + bytes_read, 1, size - bytes_read, file);
        if (result <= 0) {
            break;
        }
        bytes_read += result;
    }
}

int is_virus(unsigned char *buffer, virus *virus) {
    int i;
    for (i = 0; i < virus->length; i++) {
        if (buffer[i]!= virus->pattern[i]) {
            return 0;
        }
    }
    return 1;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "rb");
    if (file == NULL) {
        printf("Error: could not open file %s\n", argv[1]);
        return 1;
    }

    fseek(file, 0, SEEK_END);
    int file_size = ftell(file);
    if (file_size > MAX_FILE_SIZE) {
        printf("Error: file %s is too large (maximum size is %d bytes)\n", argv[1], MAX_FILE_SIZE);
        fclose(file);
        return 1;
    }

    unsigned char buffer[MAX_FILE_SIZE];
    read_file(file, buffer, file_size);
    fclose(file);

    int virus_found = 0;
    int virus_count_local = 0;
    while (virus_count_local < virus_count) {
        if (is_virus(buffer, &viruses[virus_count_local])) {
            printf("Virus '%s' found in file %s\n", viruses[virus_count_local].name, argv[1]);
            virus_found = 1;
        }
        virus_count_local++;
    }

    if (!virus_found) {
        printf("No viruses found in file %s\n", argv[1]);
    }

    return 0;
}