//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_NAME_LENGTH 100
#define MAX_VIRUS_NAME_LENGTH 50
#define MAX_VIRUS_SIG_LENGTH 100
#define MAX_FILE_SIZE 1000000

typedef struct {
    char name[MAX_VIRUS_NAME_LENGTH];
    char signature[MAX_VIRUS_SIG_LENGTH];
} virus_t;

virus_t viruses[] = {
    {"MyDoom", "X5O!P%@AP[4\PZX54(P^)7CC)7}$EICAR-STANDARD-ANTIVIRUS-TEST-FILE!$H+H*"},
    {"ILOVEYOU", "vbscript:CreateObject(\"WScript.Shell\").Run \"\"\"wscript.exe c:\\windows\\system\\KERNEL32.dll.vbs\"\", 0, True"},
    {"Melissa", "X5O!P%@AP[4\PZX54(P^)7CC)7}$EICAR-STANDARD-ANTIVIRUS-TEST-FILE!$H+H*"}
};

int num_viruses = sizeof(viruses) / sizeof(virus_t);

int scan_file(char *filename) {
    FILE *fp;
    char buffer[MAX_FILE_SIZE];
    int filesize;
    int i;

    fp = fopen(filename, "rb");
    if (fp == NULL) {
        printf("Error: could not open file %s\n", filename);
        return -1;
    }

    fseek(fp, 0, SEEK_END);
    filesize = ftell(fp);
    fseek(fp, 0, SEEK_SET);

    if (filesize > MAX_FILE_SIZE) {
        printf("Error: file %s is too large to scan\n", filename);
        fclose(fp);
        return -1;
    }

    while (fread(buffer, 1, filesize, fp) == filesize) {
        for (i = 0; i < num_viruses; i++) {
            if (strstr(buffer, viruses[i].signature)!= NULL) {
                printf("Virus found: %s\n", viruses[i].name);
                fclose(fp);
                return i + 1;
            }
        }
    }

    fclose(fp);
    return 0;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    int result = scan_file(argv[1]);
    if (result == 0) {
        printf("No viruses found in %s\n", argv[1]);
    }
    return 0;
}