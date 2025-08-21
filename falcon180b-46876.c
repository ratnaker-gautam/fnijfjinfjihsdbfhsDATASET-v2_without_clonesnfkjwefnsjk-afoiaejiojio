//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_FILE_SIZE (1024 * 1024 * 10) // 10 MB

typedef struct {
    char *name;
    char *signature;
} virus_t;

virus_t viruses[] = {
    {"MyDoom", "mydoom.exe"},
    {"Sasser", "sasser.exe"},
    {"CodeRed", "codered.exe"}
};

int num_viruses = sizeof(viruses) / sizeof(virus_t);

int is_virus(char *filename, virus_t *virus) {
    char *extension = strrchr(filename, '.');
    if (extension == NULL)
        return 0;

    int len = strlen(extension);
    if (len!= strlen(virus->signature))
        return 0;

    return!strcasecmp(extension, virus->signature);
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

    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        line[strcspn(line, "\r\n")] = '\0'; // Remove newline character

        char *token = strtok(line, " \t\r\n");
        while (token!= NULL) {
            int i;
            for (i = 0; i < num_viruses; i++) {
                if (is_virus(token, &viruses[i])) {
                    printf("Virus found: %s\n", viruses[i].name);
                    return 1;
                }
            }

            token = strtok(NULL, " \t\r\n");
        }
    }

    fclose(file);
    printf("No viruses found.\n");
    return 0;
}