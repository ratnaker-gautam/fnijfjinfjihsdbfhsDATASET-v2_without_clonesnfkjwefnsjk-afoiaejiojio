//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VIRUS_SIZE 100

typedef struct {
    char virus[MAX_VIRUS_SIZE];
    int length;
} virus_t;

virus_t viruses[] = {
    {".exe", 4},
    {".dll", 4},
    {".bat", 4},
    {".com", 4},
    {".vbs", 4},
    {".js", 3},
    {".php", 4},
    {".py", 3},
    {".scr", 4},
    {".pif", 4}
};

int virus_count = sizeof(viruses) / sizeof(virus_t);

void scan_file(FILE *file) {
    char buffer[1024];
    int i;
    int virus_found = 0;

    while (fgets(buffer, sizeof(buffer), file)!= NULL) {
        for (i = 0; i < virus_count; i++) {
            if (strstr(buffer, viruses[i].virus)!= NULL) {
                printf("Virus found: %s\n", viruses[i].virus);
                virus_found = 1;
                break;
            }
        }
        if (virus_found) {
            break;
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <file>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: could not open file.\n");
        return 1;
    }

    scan_file(file);

    fclose(file);

    return 0;
}