//GPT-4o-mini DATASET v1.0 Category: Antivirus scanner ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 1024
#define SIGNATURE_COUNT 4

typedef struct {
    char *name;
    char *signature;
} VirusSignature;

typedef struct {
    const char *file_name;
    FILE *file_pointer;
} FileHandler;

VirusSignature signatures[] = {
    {"EICAR", "X5O!P%@AP[4@$A?#P[Z86]P[Pz[PTA^ChZ^"},
    {"Simple Virus 1", "SIMPLEVIRUS1SIGNATURE"},
    {"Malware Example", "MALWARESIGNATURE1234"},
    {"Trojan Example", "TROJAN_SIGN"},
};

void initialize_file_handler(FileHandler *handler, const char *file_name) {
    handler->file_name = file_name;
    handler->file_pointer = fopen(file_name, "rb");
    if (!handler->file_pointer) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }
}

void cleanup_file_handler(FileHandler *handler) {
    if (handler->file_pointer) {
        fclose(handler->file_pointer);
    }
}

int scan_file(FileHandler *handler) {
    char buffer[BUFFER_SIZE];
    while (fread(buffer, sizeof(char), sizeof(buffer), handler->file_pointer) > 0) {
        for (int i = 0; i < SIGNATURE_COUNT; i++) {
            if (strstr(buffer, signatures[i].signature) != NULL) {
                printf("Virus found: %s in file: %s\n", signatures[i].name, handler->file_name);
                return 1; // Virus detected
            }
        }
    }
    return 0; // No virus detected
}

void display_usage(const char *program_name) {
    printf("Usage: %s <file_to_scan>\n", program_name);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        display_usage(argv[0]);
        return EXIT_FAILURE;
    }

    FileHandler handler;
    initialize_file_handler(&handler, argv[1]);

    if (scan_file(&handler)) {
        printf("Scan completed with detections.\n");
    } else {
        printf("Scan completed with no detections.\n");
    }

    cleanup_file_handler(&handler);
    return EXIT_SUCCESS;
}