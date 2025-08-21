//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_SIZE 1000000
#define VIRUS_SIGNATURE "This is a virus"

int is_infected(FILE *file) {
    char buffer[MAX_FILE_SIZE];
    int bytes_read;
    int i;
    int found = 0;

    rewind(file);
    while ((bytes_read = fread(buffer, 1, MAX_FILE_SIZE, file)) > 0) {
        for (i = 0; i < bytes_read - strlen(VIRUS_SIGNATURE); i++) {
            if (strncmp(&buffer[i], VIRUS_SIGNATURE, strlen(VIRUS_SIGNATURE)) == 0) {
                found = 1;
                break;
            }
        }
    }

    return found;
}

int main(int argc, char *argv[]) {
    FILE *file;
    int is_infected_result;

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "rb");
    if (file == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        return 1;
    }

    is_infected_result = is_infected(file);

    if (is_infected_result) {
        printf("File is infected with virus!\n");
    } else {
        printf("File is clean.\n");
    }

    fclose(file);
    return 0;
}