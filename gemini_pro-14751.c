//GEMINI-pro DATASET v1.0 Category: Antivirus scanner ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Signature database
const char *sigs[] = {
    "EICAR_TEST_FILE",
    "W95.CIH",
    "Melissa.A",
    "I-Worm.LoveLetter",
    "AnnaKournikova",
    "Nimda",
    "CodeRed",
    "SQLSlammer",
    "Blaster",
    "Sasser",
    "MyDoom",
    "Conficker",
    "Stuxnet",
    "Flame",
    "WannaCry",
    "NotPetya",
    "Petya"
};

// Scan a file for known viruses
int scan_file(const char *filename) {
    FILE *fp;
    char buffer[1024];
    int i, found = 0;

    // Open the file
    fp = fopen(filename, "rb");
    if (fp == NULL) {
        printf("Error opening file: %s\n", filename);
        return 1;
    }

    // Read the file into a buffer
    while (!feof(fp)) {
        size_t bytes_read = fread(buffer, 1, sizeof(buffer), fp);
        if (bytes_read == 0) {
            break;
        }

        // Search for virus signatures in the buffer
        for (i = 0; i < sizeof(sigs) / sizeof(sigs[0]); i++) {
            if (strstr(buffer, sigs[i]) != NULL) {
                printf("Virus found: %s\n", sigs[i]);
                found = 1;
                break;
            }
        }
    }

    // Close the file
    fclose(fp);

    return found;
}

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    // Scan the file
    int found = scan_file(argv[1]);

    // Print the results
    if (found) {
        printf("The file is infected.\n");
    } else {
        printf("The file is clean.\n");
    }

    return 0;
}