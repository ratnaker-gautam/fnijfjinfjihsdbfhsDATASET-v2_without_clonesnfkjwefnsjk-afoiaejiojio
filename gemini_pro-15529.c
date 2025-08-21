//GEMINI-pro DATASET v1.0 Category: Antivirus scanner ; Style: retro
// Retro C Antivirus Scanner

#include <stdio.h>
#include <stdint.h>

// Retro-style signature database
const uint8_t signatures[][8] = {
    {0x55, 0x89, 0xE5, 0xE8, 0x63, 0x00, 0x00, 0x00}, // EICAR test pattern
    {0x68, 0x37, 0x74, 0x6B, 0x3C, 0x75, 0x08, 0x00}, // Macro virus code
    {0x45, 0x53, 0x49, 0x47, 0x57, 0x49, 0x54, 0x42}, // "ESIGWTB" string (early virus signature)
};

// Retro-style file scanner
int scan_file(const char *filename) {
    FILE *fp;
    uint8_t buffer[1024];
    size_t size;

    // Open file in binary mode
    fp = fopen(filename, "rb");
    if (fp == NULL) {
        return -1;
    }

    // Read file into buffer
    size = fread(buffer, 1, 1024, fp);
    fclose(fp);

    // Compare buffer with signatures
    for (int i = 0; i < sizeof(signatures) / sizeof(signatures[0]); i++) {
        for (int j = 0; j < size - 8; j++) {
            if (memcmp(&buffer[j], signatures[i], 8) == 0) {
                return i; // Found a match
            }
        }
    }

    return -1; // No match found
}

// Retro-style user interface
void print_banner() {
    printf("\nRETRO ANTIVIRUS SCANNER v1.0\n");
    printf("-----------------------------\n");
}

void print_usage() {
    printf("Usage: %s <filename>\n", "antivirus");
    printf("Example: %s malware.exe\n", "antivirus");
}

void print_result(const char *filename, int result) {
    if (result == -1) {
        printf("%s: Clean\n", filename);
    } else {
        printf("%s: Infected (Signature %d)\n", filename, result);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        print_banner();
        print_usage();
        return -1;
    }

    print_banner();

    int result = scan_file(argv[1]);
    print_result(argv[1], result);

    return 0;
}