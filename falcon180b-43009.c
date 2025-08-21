//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: multivariable
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define VIRUS_COUNT 5
#define VIRUS_NAMES {"Trojan", "Worm", "Adware", "Spyware", "Keylogger"}
#define VIRUS_PATTERNS {".*\\.exe", ".*\\.dll", ".*\\.bat", ".*\\.com", ".*\\.vbs"}
#define VIRUS_SIZES {1048576, 1048576, 1048576, 1048576, 1048576}

typedef struct {
    char* name;
    char* pattern;
    int size;
} Virus;

void scan_file(FILE* file, Virus* virus) {
    char buffer[1024];
    int count = 0;

    while (fgets(buffer, sizeof(buffer), file)!= NULL) {
        count += strlen(buffer);

        if (count > virus->size) {
            printf("Possible virus found: %s\n", virus->name);
            exit(1);
        }
    }
}

int main(int argc, char** argv) {
    if (argc < 2) {
        printf("Usage: %s <file>\n", argv[0]);
        return 1;
    }

    FILE* file = fopen(argv[1], "r");

    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    Virus viruses[VIRUS_COUNT] = {{"Trojan", ".*\\.exe", 1048576},
                                  {"Worm", ".*\\.dll", 1048576},
                                  {"Adware", ".*\\.bat", 1048576},
                                  {"Spyware", ".*\\.com", 1048576},
                                  {"Keylogger", ".*\\.vbs", 1048576}};

    for (int i = 0; i < VIRUS_COUNT; i++) {
        scan_file(file, &viruses[i]);
    }

    fclose(file);
    return 0;
}