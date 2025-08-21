//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_SIZE (1024 * 1024) // 1 MB
#define MAX_VIRUS_COUNT 100
#define MAX_VIRUS_NAME_LENGTH 100

typedef struct {
    char *name;
    int length;
    unsigned char md5[16];
} virus_t;

int load_viruses(virus_t *viruses, int count) {
    FILE *fp = fopen("viruses.txt", "r");
    if (!fp) {
        printf("Error: could not open viruses.txt\n");
        exit(1);
    }

    int i = 0;
    while (i < count && fscanf(fp, "%s %d %02X:%02X:%02X:%02X:%02X:%02X:%02X:%02X:%02X:%02X:%02X:%02X:%02X:%02X", viruses[i].name, &viruses[i].length, viruses[i].md5, viruses[i].md5 + 1, viruses[i].md5 + 2, viruses[i].md5 + 3, viruses[i].md5 + 4, viruses[i].md5 + 5, viruses[i].md5 + 6, viruses[i].md5 + 7, viruses[i].md5 + 8, viruses[i].md5 + 9, viruses[i].md5 + 10, viruses[i].md5 + 11) == 14) {
        i++;
    }

    fclose(fp);
    return i;
}

int scan_file(const char *filename, virus_t *viruses, int count) {
    FILE *fp = fopen(filename, "rb");
    if (!fp) {
        printf("Error: could not open %s\n", filename);
        exit(1);
    }

    unsigned char buffer[MAX_FILE_SIZE];
    int filesize = 0;
    while (fread(buffer + filesize, 1, MAX_FILE_SIZE - filesize, fp) > 0) {
        filesize += fread(buffer + filesize, 1, MAX_FILE_SIZE - filesize, fp);
    }

    unsigned char md5[16];
    MD5(buffer, filesize, md5);

    int i;
    for (i = 0; i < count; i++) {
        if (memcmp(viruses[i].md5, md5, 16) == 0) {
            printf("%s virus found in %s\n", viruses[i].name, filename);
            return i;
        }
    }

    printf("No viruses found in %s\n", filename);
    return -1;
}

void print_usage() {
    printf("Usage: antivirus <filename>\n");
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        print_usage();
        return 1;
    }

    virus_t viruses[MAX_VIRUS_COUNT];
    int virus_count = load_viruses(viruses, MAX_VIRUS_COUNT);

    int result = scan_file(argv[1], viruses, virus_count);
    if (result >= 0) {
        printf("Found %d viruses\n", result + 1);
    }

    return 0;
}