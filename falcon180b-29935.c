//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function to compare two strings (case-insensitive)
int strcasecmp(const char* s1, const char* s2) {
    while (*s1 && *s2) {
        if (tolower(*s1)!= tolower(*s2)) {
            return *(unsigned char*)s1 - *(unsigned char*)s2;
        }
        s1++;
        s2++;
    }
    return 0;
}

// Function to scan a file for viruses
void scan_file(const char* filename) {
    FILE* file = fopen(filename, "rb");
    if (!file) {
        printf("Error opening file: %s\n", filename);
        return;
    }

    char buffer[4096];
    size_t bytes_read;
    while ((bytes_read = fread(buffer, 1, sizeof(buffer), file)) > 0) {
        char* virus_signature = "EICAR-STANDARD-ANTIVIRUS-TEST-FILE! [SAMPLE]";
        size_t virus_signature_length = strlen(virus_signature);

        for (size_t i = 0; i <= bytes_read - virus_signature_length; i++) {
            if (strcasecmp(buffer + i, virus_signature) == 0) {
                printf("Virus detected in file: %s\n", filename);
                fclose(file);
                return;
            }
        }
    }

    fclose(file);
    printf("No viruses found in file: %s\n", filename);
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    scan_file(argv[1]);
    return 0;
}