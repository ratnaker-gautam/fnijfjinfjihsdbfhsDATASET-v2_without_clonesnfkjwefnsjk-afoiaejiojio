//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_SIZE (1024 * 1024 * 10)
#define VIRUS_NAME "happyvirus"
#define VIRUS_SIZE 10

int is_infected(char *buffer, int size);
void print_usage(char *program_name);

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        print_usage(argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "rb");
    if (file == NULL) {
        printf("Error: could not open file '%s'\n", argv[1]);
        return 1;
    }

    char buffer[MAX_FILE_SIZE];
    int bytes_read = 0;
    while ((bytes_read = fread(buffer + bytes_read, 1, MAX_FILE_SIZE - bytes_read, file)) > 0) {
        int infected = is_infected(buffer, bytes_read);
        if (infected > 0) {
            printf("Virus found at offset %d\n", infected);
            return 1;
        }
    }

    fclose(file);
    printf("No virus found in '%s'\n", argv[1]);
    return 0;
}

int is_infected(char *buffer, int size) {
    int i;
    for (i = 0; i < size - VIRUS_SIZE; i++) {
        if (memcmp(buffer + i, VIRUS_NAME, VIRUS_SIZE) == 0) {
            return i;
        }
    }
    return -1;
}

void print_usage(char *program_name) {
    printf("Usage: %s <file>\n", program_name);
}