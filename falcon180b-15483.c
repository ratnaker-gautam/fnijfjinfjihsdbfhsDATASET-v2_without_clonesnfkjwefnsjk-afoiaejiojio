//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_SIZE (1024*1024*10) // 10 MB
#define VIRUS_SIGNATURE "EICAR-STANDARD-ANTIVIRUS-TEST-FILE!"

int is_virus(char* file_content, int file_size) {
    char* virus_signature = VIRUS_SIGNATURE;
    int signature_size = strlen(virus_signature);

    for (int i = 0; i < file_size - signature_size; i++) {
        if (memcmp(file_content + i, virus_signature, signature_size) == 0) {
            return 1;
        }
    }

    return 0;
}

int main(int argc, char** argv) {
    if (argc < 2) {
        printf("Usage: %s <file>\n", argv[0]);
        return 1;
    }

    FILE* file = fopen(argv[1], "rb");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    fseek(file, 0, SEEK_END);
    int file_size = ftell(file);
    if (file_size > MAX_FILE_SIZE) {
        printf("File is too large.\n");
        fclose(file);
        return 1;
    }

    char* file_content = malloc(file_size);
    if (file_content == NULL) {
        printf("Error allocating memory.\n");
        fclose(file);
        return 1;
    }

    fseek(file, 0, SEEK_SET);
    if (fread(file_content, file_size, 1, file)!= 1) {
        printf("Error reading file.\n");
        free(file_content);
        fclose(file);
        return 1;
    }

    int is_infected = is_virus(file_content, file_size);

    if (is_infected) {
        printf("File is infected with a virus.\n");
    } else {
        printf("File is clean.\n");
    }

    free(file_content);
    fclose(file);

    return 0;
}