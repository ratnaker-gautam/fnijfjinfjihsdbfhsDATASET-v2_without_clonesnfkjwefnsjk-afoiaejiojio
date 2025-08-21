//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_SIZE 1024*1024*10 // 10MB
#define MAX_VIRUS_SIGNATURES 10

// Virus signatures
char* virus_signatures[MAX_VIRUS_SIGNATURES] = {"eicar", "test", "virus", "malware", "trojan", "worm", "backdoor", "keylogger", "spyware", "adware"};

int is_virus(char* file_content) {
    int i;
    for(i = 0; i < MAX_VIRUS_SIGNATURES; i++) {
        if(strstr(file_content, virus_signatures[i])!= NULL) {
            return 1;
        }
    }
    return 0;
}

int scan_file(char* filename) {
    FILE* file;
    char* file_content = NULL;
    size_t file_size = 0;
    int is_infected = 0;

    file = fopen(filename, "rb");
    if(file == NULL) {
        printf("Error: Could not open file '%s'\n", filename);
        return 1;
    }

    fseek(file, 0, SEEK_END);
    file_size = ftell(file);
    if(file_size > MAX_FILE_SIZE) {
        printf("Warning: File '%s' is too large to scan\n", filename);
        fclose(file);
        return 0;
    }

    rewind(file);
    file_content = (char*) malloc(file_size + 1);
    if(file_content == NULL) {
        printf("Error: Could not allocate memory for file content\n");
        fclose(file);
        return 1;
    }

    fread(file_content, file_size, 1, file);
    file_content[file_size] = '\0';

    is_infected = is_virus(file_content);

    free(file_content);
    fclose(file);

    if(is_infected) {
        printf("Virus found in file '%s'\n", filename);
    } else {
        printf("File '%s' is clean\n", filename);
    }

    return 0;
}

int main(int argc, char* argv[]) {
    if(argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    scan_file(argv[1]);

    return 0;
}