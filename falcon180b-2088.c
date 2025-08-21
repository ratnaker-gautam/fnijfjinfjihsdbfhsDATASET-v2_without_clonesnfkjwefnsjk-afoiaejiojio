//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_FILE_SIZE 1024*1024*10 // 10 MB

typedef struct {
    char *filename;
    char *virusname;
} virus_t;

virus_t viruses[] = {
    {"eicar.com", "EICAR-Test-File"},
    {"test.exe", "W32.Stration"},
    {"hello.txt", "Trojan.Generic"}
};

int num_viruses = sizeof(viruses)/sizeof(virus_t);

int is_infected(FILE *file, virus_t *virus) {
    char buffer[1024];
    int found = 0;

    while (!feof(file)) {
        fread(buffer, 1, 1024, file);
        int i;
        for (i = 0; i < strlen(virus->virusname); i++) {
            if (tolower(buffer[i])!= tolower(virus->virusname[i])) {
                break;
            }
            if (i == strlen(virus->virusname)-1) {
                found = 1;
                break;
            }
        }
        if (found) {
            break;
        }
    }

    return found;
}

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "rb");
    if (file == NULL) {
        printf("Error: could not open file.\n");
        return 1;
    }

    int infected = 0;

    fseek(file, 0, SEEK_END);
    long filesize = ftell(file);
    if (filesize > MAX_FILE_SIZE) {
        printf("Error: file is too large.\n");
        fclose(file);
        return 1;
    }

    fseek(file, 0, SEEK_SET);

    while (!feof(file)) {
        virus_t *virus = viruses;
        while (virus < viruses + num_viruses) {
            if (is_infected(file, virus)) {
                printf("Infected with %s\n", virus->virusname);
                infected = 1;
                break;
            }
            virus++;
        }
        if (infected) {
            break;
        }
    }

    fclose(file);

    if (infected) {
        return 1;
    } else {
        return 0;
    }
}