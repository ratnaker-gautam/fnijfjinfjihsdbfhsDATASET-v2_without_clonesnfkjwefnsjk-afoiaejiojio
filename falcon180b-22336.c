//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_FILE_SIZE (1024 * 1024 * 10) // 10 MB
#define VIRUS_SIGNATURE "X5O!P%@AP[4\PZX54(P^)7CC)7}$EICAR-STANDARD-ANTIVIRUS-TEST-FILE!$H+H*"

typedef struct {
    char *name;
    char *extension;
    char *signature;
} Virus;

Virus viruses[] = {
    {"EICAR", "COM", VIRUS_SIGNATURE},
    {"EICAR", "EXE", VIRUS_SIGNATURE},
    {"EICAR", "DLL", VIRUS_SIGNATURE},
    {"EICAR", "SYS", VIRUS_SIGNATURE},
    {NULL, NULL, NULL}
};

int is_virus(FILE *file, Virus *virus) {
    char buffer[1024];
    size_t bytes_read;
    int found = 0;

    while ((bytes_read = fread(buffer, 1, sizeof(buffer), file)) > 0) {
        char *p = memchr(buffer, virus->signature[0], bytes_read);

        while (p!= NULL) {
            int i;

            for (i = 0; i < strlen(virus->signature); i++) {
                if (tolower(p[i])!= tolower(virus->signature[i])) {
                    break;
                }
            }

            if (i == strlen(virus->signature)) {
                found = 1;
                break;
            }

            p = memchr(p + 1, virus->signature[0], bytes_read - (p - buffer));
        }
    }

    return found;
}

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <file>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "rb");

    if (file == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        return 1;
    }

    Virus *virus = viruses;

    while (virus->name!= NULL) {
        if (is_virus(file, virus)) {
            printf("Virus found: %s\n", virus->name);
            fclose(file);
            return 1;
        }

        virus++;
    }

    printf("No virus found.\n");
    fclose(file);
    return 0;
}