//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_FILE_NAME_LEN 256
#define MAX_VIRUS_NAME_LEN 32
#define MAX_VIRUS_CODE_LEN 1024

typedef struct {
    char *name;
    char *code;
} Virus;

Virus viruses[] = {
    {"Creeper", "DELETE *.*\n"},
    {"Brain", "MOVE C:\\WINDOWS\\SYSTEM32\\*.* TO C:\\WINDOWS\\SYSTEM\\\n"},
    {"I Love You", "MOVE %USERPROFILE%\\*.* TO %TEMP%\\\n"},
    {"Sasser", "MOVE C:\\WINDOWS\\SYSTEM32\\*.* TO C:\\WINDOWS\\SYSTEM\\\n"},
    {"WannaCry", "MOVE C:\\*.* TO C:\\WINDOWS\\SYSTEM32\\\n"},
    {NULL, NULL}
};

int num_viruses = sizeof(viruses) / sizeof(Virus);

int is_virus(char *file_name) {
    int i;
    for (i = 0; i < num_viruses; i++) {
        if (strcasecmp(file_name, viruses[i].name) == 0) {
            return 1;
        }
    }
    return 0;
}

void scan_file(char *file_name) {
    FILE *fp;
    char buf[MAX_FILE_NAME_LEN];
    char *ext;
    int found_virus = 0;
    fp = fopen(file_name, "rb");
    if (fp == NULL) {
        printf("Error opening file %s\n", file_name);
        return;
    }
    while (fgets(buf, MAX_FILE_NAME_LEN, fp)!= NULL) {
        buf[strcspn(buf, "\r\n")] = '\0';
        if (is_virus(buf)) {
            found_virus = 1;
            break;
        }
    }
    fclose(fp);
    if (found_virus) {
        printf("Virus found in file %s\n", file_name);
        system("pause");
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <file>\n", argv[0]);
        return 1;
    }
    scan_file(argv[1]);
    return 0;
}