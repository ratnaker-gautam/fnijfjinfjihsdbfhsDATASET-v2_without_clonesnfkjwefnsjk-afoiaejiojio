//GEMINI-pro DATASET v1.0 Category: Antivirus scanner ; Style: standalone
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <errno.h>

// Signature database
#define SIGNATURE_COUNT 10
char signatures[SIGNATURE_COUNT][512] = {
    "EICAR_STANDARD_ANTIVIRUS_TEST_FILE",
    "W32.Nimda.A@mm",
    "Trojan.Agent.IMF@mm",
    "Worm.Mydoom.A@mm",
    "Trojan.Downloader.Agent.QEX@mm",
    "Worm.Sasser.A@mm",
    "Trojan.Downloader.VB.ZY@mm",
    "Worm.Sobig.F@mm",
    "Trojan.Downloader.VB.YC@mm",
    "Worm.Bagle.AG@mm"
};

// File scanning function
int scan_file(FILE *fp) {
    int i;
    char buf[1024];

    // Read file into buffer
    while (fgets(buf, sizeof(buf), fp) != NULL) {
        // Check for each signature in the database
        for (i = 0; i < SIGNATURE_COUNT; i++) {
            if (strstr(buf, signatures[i]) != NULL) {
                return 1; // Virus detected
            }
        }
    }

    return 0; // No virus detected
}

// Main function
int main(int argc, char *argv[]) {
    FILE *fp;
    int result;

    if (argc < 2) {
        printf("Usage: %s <file_path>\n", argv[0]);
        return 1;
    }

    // Open file for scanning
    fp = fopen(argv[1], "rb");
    if (fp == NULL) {
        perror("Error opening file");
        return 1;
    }

    // Scan file
    result = scan_file(fp);

    // Close file
    fclose(fp);

    // Print result
    if (result) {
        printf("Virus detected in %s\n", argv[1]);
    } else {
        printf("No virus detected in %s\n", argv[1]);
    }

    return 0;
}