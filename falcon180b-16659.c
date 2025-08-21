//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <dirent.h>

#define MAX_FILE_NAME_LENGTH 256
#define MAX_VIRUS_SIGNATURES 100
#define MAX_VIRUS_NAME_LENGTH 32

typedef struct {
    char file_name[MAX_FILE_NAME_LENGTH];
    char virus_name[MAX_VIRUS_NAME_LENGTH];
} virus_signature_t;

virus_signature_t virus_signatures[MAX_VIRUS_SIGNATURES] = {
    {"WannaCry.exe", "WannaCry"},
    {"Locky.exe", "Locky"},
    {"Petya.exe", "Petya"},
    {"NotPetya.exe", "NotPetya"},
    {"BadRabbit.exe", "BadRabbit"}
};

int num_virus_signatures = sizeof(virus_signatures) / sizeof(virus_signature_t);

void scan_directory(char* directory) {
    DIR* dir;
    struct dirent* ent;
    dir = opendir(directory);

    if (dir!= NULL) {
        while ((ent = readdir(dir))!= NULL) {
            if (ent->d_type == DT_REG) {
                char file_path[MAX_FILE_NAME_LENGTH];
                sprintf(file_path, "%s/%s", directory, ent->d_name);
                scan_file(file_path);
            }
        }
        closedir(dir);
    }
}

void scan_file(char* file_path) {
    FILE* file;
    char buffer[1024];
    int bytes_read;
    int file_size = 0;
    int i;

    file = fopen(file_path, "rb");

    if (file!= NULL) {
        while ((bytes_read = fread(buffer, 1, 1024, file)) > 0) {
            file_size += bytes_read;
            for (i = 0; i < num_virus_signatures; i++) {
                if (memcmp(buffer, virus_signatures[i].virus_name, strlen(virus_signatures[i].virus_name)) == 0) {
                    printf("Virus found: %s\n", virus_signatures[i].virus_name);
                    return;
                }
            }
        }
        fclose(file);
    }
}

int main(int argc, char** argv) {
    if (argc < 2) {
        printf("Usage: %s [directory]\n", argv[0]);
        return 1;
    }

    scan_directory(argv[1]);

    return 0;
}