//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define VIRUS_SIGNATURES_SIZE 100
#define MAX_FILE_SIZE 1048576 // 1 MB

typedef struct {
    char *name;
    char *signature;
} virus_signature_t;

virus_signature_t virus_signatures[] = {
    {"WannaCry", "fc37c0d9f8efb3bb"},
    {"Locky", "6c8d9e8ef6c2b6dc"},
    {"Petya", "fc37c0d9f8efb3bb"}
};

int num_signatures() {
    return sizeof(virus_signatures) / sizeof(virus_signature_t);
}

int scan_file(char *filename) {
    FILE *file;
    char buffer[MAX_FILE_SIZE];
    int file_size = 0;

    file = fopen(filename, "rb");
    if (file == NULL) {
        printf("Error: Could not open file %s\n", filename);
        return 1;
    }

    while (fread(buffer, 1, MAX_FILE_SIZE - file_size, file) > 0) {
        file_size += fread(buffer, 1, MAX_FILE_SIZE - file_size, file);
    }

    fclose(file);

    int i;
    for (i = 0; i < num_signatures(); i++) {
        virus_signature_t signature = virus_signatures[i];
        if (memmem(buffer, file_size, signature.signature, strlen(signature.signature))!= NULL) {
            printf("Virus detected: %s\n", signature.name);
            return 1;
        }
    }

    printf("No viruses found in %s\n", filename);
    return 0;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    char *filename = argv[1];
    int result = scan_file(filename);

    return result;
}