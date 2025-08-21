//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_FILE_SIZE 1000000
#define BUFFER_SIZE 1024
#define VIRUS_SIGNATURE "This is a virus!"

int is_virus(char* file_contents) {
    int virus_found = 0;
    int i = 0;
    while (file_contents[i]!= '\0') {
        if (tolower(file_contents[i]) == tolower(VIRUS_SIGNATURE[i % strlen(VIRUS_SIGNATURE)])) {
            virus_found = 1;
            break;
        }
        i++;
    }
    return virus_found;
}

void scan_file(char* filename) {
    FILE* file = fopen(filename, "rb");
    if (file == NULL) {
        printf("Error: could not open file %s\n", filename);
        return;
    }

    char buffer[BUFFER_SIZE];
    int file_size = 0;

    while (fgets(buffer, BUFFER_SIZE, file)!= NULL) {
        file_size += strlen(buffer);
        if (file_size > MAX_FILE_SIZE) {
            printf("Error: file %s is too large\n", filename);
            fclose(file);
            return;
        }
    }

    char* file_contents = malloc(file_size + 1);
    if (file_contents == NULL) {
        printf("Error: could not allocate memory for file contents\n");
        fclose(file);
        return;
    }

    file_size = 0;
    while (fgets(buffer, BUFFER_SIZE, file)!= NULL) {
        strcat(file_contents, buffer);
        file_size += strlen(buffer);
    }

    if (is_virus(file_contents)) {
        printf("Virus found in file %s\n", filename);
    } else {
        printf("No virus found in file %s\n", filename);
    }

    free(file_contents);
    fclose(file);
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    scan_file(argv[1]);

    return 0;
}