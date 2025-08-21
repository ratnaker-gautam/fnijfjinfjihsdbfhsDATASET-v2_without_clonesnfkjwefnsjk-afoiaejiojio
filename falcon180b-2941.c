//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>

#define MAX_FILE_NAME 100
#define MAX_VIRUS_NAME 100
#define MAX_VIRUS_CODE 1000

typedef struct {
    char file_name[MAX_FILE_NAME];
    char virus_name[MAX_VIRUS_NAME];
    char virus_code[MAX_VIRUS_CODE];
} VIRUS_INFO;

VIRUS_INFO virus_database[] = {
    {"autorun.inf", "Worm.Autorun", "This virus creates a new autorun.inf file in every directory it infects."},
    {"svchost.exe", "Trojan.Win32.Agent", "This virus disguises itself as a legitimate Windows process and can steal sensitive information."},
    {"explorer.exe", "Trojan.Win32.VB", "This virus can modify the Windows Explorer to hide files and folders."}
};

int virus_database_size = sizeof(virus_database) / sizeof(VIRUS_INFO);

void scan_file(char *file_name) {
    int i;
    FILE *file;
    char buffer[1024];
    size_t bytes_read;
    char *virus_name, *virus_code;

    file = fopen(file_name, "rb");
    if (file == NULL) {
        printf("Error: Cannot open file %s.\n", file_name);
        return;
    }

    for (i = 0; i < virus_database_size; i++) {
        virus_name = virus_database[i].virus_name;
        virus_code = virus_database[i].virus_code;

        while ((bytes_read = fread(buffer, 1, 1024, file)) > 0) {
            char *p;
            int j;

            for (j = 0; j < bytes_read - strlen(virus_code) + 1; j++) {
                p = strstr(buffer, virus_code);
                if (p!= NULL) {
                    printf("Virus found: %s\n", virus_name);
                    return;
                }
            }
        }
    }

    printf("File %s is clean.\n", file_name);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <file>\n", argv[0]);
        return 1;
    }

    scan_file(argv[1]);

    return 0;
}