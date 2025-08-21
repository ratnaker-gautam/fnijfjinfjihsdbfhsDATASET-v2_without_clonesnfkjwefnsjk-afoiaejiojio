//GEMINI-pro DATASET v1.0 Category: Antivirus scanner ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <elf.h>

// Let's keep it simple and use a hardcoded signature for now
unsigned char signature[] = {0x41, 0x41, 0x41, 0x41}; // Replace with actual signature

// Helper function to check if a file is an ELF executable
int is_elf(const char *filename) {
    int fd = open(filename, O_RDONLY);
    if (fd < 0) {
        perror("open");
        return 0;
    }

    Elf64_Ehdr header;
    if (read(fd, &header, sizeof(Elf64_Ehdr)) != sizeof(Elf64_Ehdr)) {
        perror("read");
        close(fd);
        return 0;
    }

    close(fd);

    return header.e_ident[EI_MAG0] == ELFMAG0 &&
           header.e_ident[EI_MAG1] == ELFMAG1 &&
           header.e_ident[EI_MAG2] == ELFMAG2 &&
           header.e_ident[EI_MAG3] == ELFMAG3;
}

// Main scanning function
int scan(const char *filename) {
    // Check if the file is an ELF executable
    if (!is_elf(filename)) {
        fprintf(stderr, "%s is not an ELF executable\n", filename);
        return 1;
    }

    // Open the file
    int fd = open(filename, O_RDONLY);
    if (fd < 0) {
        perror("open");
        return 1;
    }

    // Get the file size
    struct stat sb;
    if (fstat(fd, &sb) < 0) {
        perror("fstat");
        close(fd);
        return 1;
    }

    // Read the entire file into memory
    char *buf = malloc(sb.st_size);
    if (buf == NULL) {
        perror("malloc");
        close(fd);
        return 1;
    }

    if (read(fd, buf, sb.st_size) != sb.st_size) {
        perror("read");
        close(fd);
        free(buf);
        return 1;
    }

    close(fd);

    // Search for the signature in the file
    char *found = strstr(buf, signature);

    // Clean up
    free(buf);

    // Return 1 if the signature was found, 0 otherwise
    return found != NULL;
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    char *filename = argv[1];

    // Check if the file is an ELF executable
    if (!is_elf(filename)) {
        fprintf(stderr, "%s is not an ELF executable\n", filename);
        return 1;
    }

    // Scan the file for the signature
    int infected = scan(filename);

    if (infected) {
        fprintf(stderr, "%s is infected!\n", filename);
    } else {
        fprintf(stdout, "%s is clean\n", filename);
    }

    return 0;
}