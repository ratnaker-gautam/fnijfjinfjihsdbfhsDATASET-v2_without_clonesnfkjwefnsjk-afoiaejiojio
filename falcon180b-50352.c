//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>

#define BUFFER_SIZE 1024
#define VIRUS_SIGNATURE "X5O!P%@AP[4\PZX54(P^)7CC)7}$EICAR-STANDARD-ANTIVIRUS-TEST-FILE!$H+H*"
#define VIRUS_SIGNATURE_LENGTH 68

int is_virus(const char* file_path) {
    FILE* file = fopen(file_path, "rb");
    if (file == NULL) {
        printf("Error opening file %s\n", file_path);
        return 1;
    }

    char buffer[BUFFER_SIZE];
    int bytes_read = 0;
    while ((bytes_read = fread(buffer, 1, BUFFER_SIZE, file)) > 0) {
        for (int i = 0; i < bytes_read - VIRUS_SIGNATURE_LENGTH + 1; i++) {
            if (memcmp(buffer + i, VIRUS_SIGNATURE, VIRUS_SIGNATURE_LENGTH) == 0) {
                printf("Virus found in file %s\n", file_path);
                fclose(file);
                return 1;
            }
        }
    }

    fclose(file);
    return 0;
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Usage: %s <file_path>\n", argv[0]);
        return 1;
    }

    const char* file_path = argv[1];
    int is_infected = is_virus(file_path);

    if (is_infected) {
        return 1;
    } else {
        printf("File %s is clean\n", file_path);
        return 0;
    }
}