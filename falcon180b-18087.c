//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TRUE 1
#define FALSE 0
#define MAX_FILE_SIZE 1000000

typedef struct {
    char *name;
    char *signature;
    int offset;
} virus_t;

virus_t viruses[] = {
    {"I_Love_You", "love", 0},
    {"MyDoom", "mydoom", 0},
    {"ILOVEYOU", "i_love_you", 0},
    {"CodeRed", "codered", 0},
    {"Melissa", "melissa", 0},
    {"Slammer", "slammer", 0},
    {"Stuxnet", "stuxnet", 0}
};

int num_viruses = sizeof(viruses) / sizeof(virus_t);

void scan_file(FILE *file, virus_t *virus) {
    char buffer[MAX_FILE_SIZE];
    int buffer_size = fread(buffer, 1, MAX_FILE_SIZE, file);
    if (buffer_size <= 0) {
        return;
    }
    int i;
    for (i = 0; i < buffer_size - strlen(virus->signature); i++) {
        if (strncmp(&buffer[i], virus->signature, strlen(virus->signature)) == 0) {
            printf("Possible virus found: %s\n", virus->name);
            return;
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <file>\n", argv[0]);
        return 1;
    }
    FILE *file = fopen(argv[1], "rb");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }
    int infected = FALSE;
    printf("Scanning for viruses...\n");
    int i;
    for (i = 0; i < num_viruses; i++) {
        scan_file(file, &viruses[i]);
    }
    if (!infected) {
        printf("File is clean.\n");
    }
    fclose(file);
    return 0;
}