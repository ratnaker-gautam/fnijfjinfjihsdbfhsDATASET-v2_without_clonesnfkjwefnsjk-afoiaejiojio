//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_SIZE 1024
#define MAX_FILE_SIZE (1024 * 1024 * 10) // 10 MB
#define VIRUS_SIGNATURE "Hello, World!"

int is_virus(char *line);
int scan_file(FILE *file);

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: could not open file '%s'\n", argv[1]);
        return 1;
    }

    int result = scan_file(file);
    fclose(file);

    if (result == 0) {
        printf("File is clean.\n");
    } else {
        printf("File is infected with a virus.\n");
    }

    return 0;
}

int is_virus(char *line) {
    return strstr(line, VIRUS_SIGNATURE)!= NULL;
}

int scan_file(FILE *file) {
    char line[MAX_LINE_SIZE];
    int line_count = 0;
    int virus_count = 0;

    while (fgets(line, MAX_LINE_SIZE, file)!= NULL) {
        line_count++;

        if (is_virus(line)) {
            virus_count++;
        }
    }

    if (virus_count > 0) {
        printf("Found %d instances of the virus in %d lines.\n", virus_count, line_count);
        return 1;
    } else {
        printf("Scanned %d lines and found no viruses.\n", line_count);
        return 0;
    }
}