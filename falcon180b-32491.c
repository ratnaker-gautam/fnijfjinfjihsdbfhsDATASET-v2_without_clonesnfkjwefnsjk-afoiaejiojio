//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_FILE_SIZE 1024 * 1024
#define MAX_LINE_SIZE 1024
#define MAX_VIRUSES 10
#define MAX_VIRUS_LEN 1024

typedef struct {
    char *name;
    char *signature;
} virus_t;

virus_t viruses[MAX_VIRUSES];
int num_viruses;

void init_viruses() {
    num_viruses = 0;
    viruses[num_viruses++] = (virus_t) {.name = "MyDoom",.signature = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789+/" };
    viruses[num_viruses++] = (virus_t) {.name = "I Love You",.signature = "vbscript:LoveLetter(A-Za-z0-9._%+-)=0" };
    viruses[num_viruses++] = (virus_t) {.name = "Slammer",.signature = "GET / HTTP/1.0\r\nHost: www.microsoft.com\r\n\r\n" };
}

int scan_file(const char *filename) {
    FILE *file;
    char line[MAX_LINE_SIZE];
    int line_num = 0;
    int found_virus = 0;

    file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening file %s\n", filename);
        return 1;
    }

    while (fgets(line, MAX_LINE_SIZE, file)!= NULL) {
        line_num++;
        int i;
        for (i = 0; i < num_viruses; i++) {
            if (strstr(line, viruses[i].signature)!= NULL) {
                printf("Virus found on line %d: %s\n", line_num, viruses[i].name);
                found_virus = 1;
                break;
            }
        }
        if (found_virus) break;
    }

    fclose(file);
    return found_virus;
}

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    init_viruses();
    int result = scan_file(argv[1]);

    return result;
}