//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_SIZE 1024
#define MAX_FILE_SIZE (1024 * 1024)
#define MAX_VIRUS_SIGNATURES 100
#define MAX_VIRUS_NAME_SIZE 64

typedef struct {
    char name[MAX_VIRUS_NAME_SIZE];
    char signature[MAX_LINE_SIZE];
} virus_t;

int load_virus_signatures(virus_t *signatures) {
    FILE *fp = fopen("virus_signatures.txt", "r");
    if (!fp) {
        return 0;
    }

    int count = 0;
    while (fgets(signatures[count].signature, MAX_LINE_SIZE, fp)!= NULL) {
        signatures[count].name[0] = '\0';
        count++;
    }

    fclose(fp);
    return count;
}

int scan_file(FILE *fp, virus_t *signatures, int num_signatures) {
    char line[MAX_LINE_SIZE];
    int line_num = 0;

    while (fgets(line, MAX_LINE_SIZE, fp)!= NULL) {
        line_num++;

        int i;
        for (i = 0; i < num_signatures; i++) {
            if (strstr(line, signatures[i].signature)!= NULL) {
                printf("Virus detected on line %d: %s\n", line_num, signatures[i].name);
                return 1;
            }
        }
    }

    return 0;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (!fp) {
        printf("Error: could not open file '%s'\n", argv[1]);
        return 1;
    }

    virus_t signatures[MAX_VIRUS_SIGNATURES];
    int num_signatures = load_virus_signatures(signatures);

    int result = scan_file(fp, signatures, num_signatures);

    fclose(fp);
    return result;
}