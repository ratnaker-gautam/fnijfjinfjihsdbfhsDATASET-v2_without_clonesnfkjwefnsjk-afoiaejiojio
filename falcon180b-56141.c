//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_SIZE (1024 * 1024) // 1 MB
#define VIRUS_SIGNATURE "EICAR-STANDARD-ANTIVIRUS-TEST-FILE!"

int is_virus(char* file_content) {
    if (strstr(file_content, VIRUS_SIGNATURE)!= NULL) {
        printf("Virus found!\n");
        return 1;
    } else {
        printf("No virus found.\n");
        return 0;
    }
}

void scan_file(char* file_path) {
    FILE* file;
    char* file_content = NULL;
    size_t file_size = 0;

    // Open the file
    file = fopen(file_path, "rb");
    if (file == NULL) {
        printf("Error opening file: %s\n", file_path);
        exit(1);
    }

    // Read the file content into memory
    fseek(file, 0, SEEK_END);
    file_size = ftell(file);
    if (file_size > MAX_FILE_SIZE) {
        printf("File is too large: %s\n", file_path);
        fclose(file);
        exit(1);
    }
    rewind(file);
    file_content = malloc(file_size + 1);
    if (file_content == NULL) {
        printf("Memory error.\n");
        fclose(file);
        exit(1);
    }
    fread(file_content, file_size, 1, file);
    file_content[file_size] = '\0';

    // Scan the file content for viruses
    is_virus(file_content);

    // Free memory and close the file
    free(file_content);
    fclose(file);
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Usage: %s <file>\n", argv[0]);
        exit(1);
    }

    scan_file(argv[1]);

    return 0;
}