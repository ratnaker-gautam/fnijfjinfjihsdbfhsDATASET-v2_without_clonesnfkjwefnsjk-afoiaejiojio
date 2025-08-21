//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_SIZE (1024 * 1024 * 100) // 100 MB
#define VIRUS_SIGNATURE "EICAR-STANDARD-ANTIVIRUS-TEST-FILE!"

int check_file(const char *filename, const char *signature) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        printf("Error: Could not open file %s\n", filename);
        return 1;
    }

    char buffer[1024];
    int bytes_read;
    int total_bytes_read = 0;

    while ((bytes_read = fread(buffer, 1, sizeof(buffer), file)) > 0) {
        total_bytes_read += bytes_read;
        if (total_bytes_read > MAX_FILE_SIZE) {
            printf("Error: File %s is too large\n", filename);
            fclose(file);
            return 1;
        }

        char *pos = strstr(buffer, signature);
        if (pos) {
            printf("Virus found in file %s\n", filename);
            fclose(file);
            return 1;
        }
    }

    fclose(file);
    printf("File %s is clean\n", filename);
    return 0;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    const char *filename = argv[1];
    int result = check_file(filename, VIRUS_SIGNATURE);

    return result;
}