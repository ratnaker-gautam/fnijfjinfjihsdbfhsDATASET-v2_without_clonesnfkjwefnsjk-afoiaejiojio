//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: realistic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>

#define MAX_FILE_SIZE (1024 * 1024 * 10) // 10 MB
#define VIRUS_SIGNATURE "X5O!P%@AP[4\PZX54(P^)7CC)7}$EICAR-STANDARD-ANTIVIRUS-TEST-FILE!$H+H*"
#define VIRUS_SIGNATURE_SIZE (strlen(VIRUS_SIGNATURE))

int is_file_infected(FILE *file);
int scan_file(const char *filename);

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    const char *filename = argv[1];
    int result = scan_file(filename);

    if (result == 0) {
        printf("File is clean.\n");
    } else {
        printf("File is infected with a virus.\n");
    }

    return 0;
}

int is_file_infected(FILE *file) {
    unsigned char buffer[VIRUS_SIGNATURE_SIZE];
    size_t bytes_read = fread(buffer, 1, VIRUS_SIGNATURE_SIZE, file);

    if (bytes_read!= VIRUS_SIGNATURE_SIZE) {
        return 0;
    }

    return (memcmp(buffer, VIRUS_SIGNATURE, VIRUS_SIGNATURE_SIZE) == 0);
}

int scan_file(const char *filename) {
    FILE *file = fopen(filename, "rb");
    if (file == NULL) {
        printf("Error: could not open file '%s'.\n", filename);
        return 1;
    }

    struct stat file_stat;
    if (fstat(fileno(file), &file_stat) == -1) {
        printf("Error: could not get file size for '%s'.\n", filename);
        fclose(file);
        return 1;
    }

    if (file_stat.st_size > MAX_FILE_SIZE) {
        printf("Error: file '%s' is too large to scan (max size is 10 MB).\n", filename);
        fclose(file);
        return 1;
    }

    int infected = is_file_infected(file);
    fclose(file);

    return infected;
}