//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function prototypes
void scan_file(FILE *file);
void print_summary(int num_viruses);

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "rb");
    if (file == NULL) {
        printf("Error: could not open file '%s'\n", argv[1]);
        return 1;
    }

    scan_file(file);

    fclose(file);
    return 0;
}

void scan_file(FILE *file) {
    unsigned char buffer[4096];
    int num_viruses = 0;

    while (fread(buffer, sizeof(unsigned char), sizeof(buffer), file) > 0) {
        int i;
        for (i = 0; i < (int)sizeof(buffer) - 1; i++) {
            if ((buffer[i] == 0xE9) && (isprint(buffer[i+1]))) {
                // Found virus signature
                printf("Virus found at offset %d\n", i);
                num_viruses++;
            }
        }
    }

    print_summary(num_viruses);
}

void print_summary(int num_viruses) {
    if (num_viruses == 0) {
        printf("No viruses found.\n");
    } else if (num_viruses == 1) {
        printf("1 virus found.\n");
    } else {
        printf("%d viruses found.\n", num_viruses);
    }
}