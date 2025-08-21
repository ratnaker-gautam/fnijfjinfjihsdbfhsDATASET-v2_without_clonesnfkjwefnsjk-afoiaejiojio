//GEMINI-pro DATASET v1.0 Category: Antivirus scanner ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Signature database: malware signatures known to the scanner
const char *signatures[] = {
    "EICAR_Test_File",           // EICAR test virus
    "EB 58 90 3D 01 00 00",     // MS-DOS EXE stub
    "4D 5A 90 00 03 00 00 00", // MZ header (MS-DOS executable)
};

// Compare buffer contents with a signature
int compare_signature(const char *buffer, const char *signature) {
    size_t buffer_len = strlen(buffer);
    size_t signature_len = strlen(signature);

    if (buffer_len < signature_len) {
        return 0;   // buffer too short to contain signature
    }

    return memcmp(buffer, signature, signature_len) == 0;
}

// Scan a file for malware signatures
int scan_file(const char *filename) {
    FILE *fp;
    char buffer[1024];

    // Open the file
    if ((fp = fopen(filename, "rb")) == NULL) {
        perror("fopen");
        return 1;
    }

    // Read the file in chunks and compare each chunk with known signatures
    while (fread(buffer, sizeof(char), sizeof(buffer), fp) > 0) {
        for (int i = 0; i < sizeof(signatures) / sizeof(signatures[0]); i++) {
            if (compare_signature(buffer, signatures[i])) {
                printf("Malware detected in '%s': %s\n", filename, signatures[i]);
                fclose(fp);
                return 1;
            }
        }
    }

    fclose(fp);
    return 0;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {   // No filename specified as argument
        printf("Usage: %s filename\n", argv[0]);
        return 1;
    }

    // Scan the specified file
    int result = scan_file(argv[1]);

    if (result == 0) {
        printf("No malware detected in '%s'\n", argv[1]);
    }

    return result;
}