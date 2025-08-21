//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

// Function prototypes
void scan_file(FILE *file);
bool is_virus(char *line);

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open file '%s'.\n", argv[1]);
        return 1;
    }

    scan_file(file);

    fclose(file);
    return 0;
}

void scan_file(FILE *file) {
    char line[1024];
    int line_number = 1;

    while (fgets(line, sizeof(line), file)!= NULL) {
        if (is_virus(line)) {
            printf("Virus found on line %d:\n%s\n", line_number, line);
        }
        line_number++;
    }
}

bool is_virus(char *line) {
    int i;

    // Check for common virus signatures
    if (strstr(line, "Virus")!= NULL) {
        return true;
    }
    if (strstr(line, "Trojan")!= NULL) {
        return true;
    }
    if (strstr(line, "Worm")!= NULL) {
        return true;
    }

    // Check for suspicious keywords
    if (strstr(line, "password")!= NULL) {
        return true;
    }
    if (strstr(line, "admin")!= NULL) {
        return true;
    }
    if (strstr(line, "root")!= NULL) {
        return true;
    }

    // Check for suspicious characters
    for (i = 0; i < strlen(line); i++) {
        if (!isalnum(line[i]) &&!isspace(line[i])) {
            return true;
        }
    }

    return false;
}