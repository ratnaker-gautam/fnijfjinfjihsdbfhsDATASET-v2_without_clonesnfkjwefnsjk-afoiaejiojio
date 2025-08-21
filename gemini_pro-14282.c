//GEMINI-pro DATASET v1.0 Category: Metadata Extractor ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <elf.h>

int main(int argc, char *argv[])
{
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    int fd = open(argv[1], O_RDONLY);
    if (fd == -1) {
        perror("open");
        return EXIT_FAILURE;
    }

    struct stat st;
    if (fstat(fd, &st) == -1) {
        perror("fstat");
        close(fd);
        return EXIT_FAILURE;
    }

    if (!S_ISREG(st.st_mode)) {
        fprintf(stderr, "%s is not a regular file\n", argv[1]);
        close(fd);
        return EXIT_FAILURE;
    }

    Elf64_Ehdr ehdr;
    if (read(fd, &ehdr, sizeof(ehdr)) != sizeof(ehdr)) {
        perror("read");
        close(fd);
        return EXIT_FAILURE;
    }

    if (ehdr.e_ident[EI_MAG0] != ELFMAG0 || ehdr.e_ident[EI_MAG1] != ELFMAG1 ||
        ehdr.e_ident[EI_MAG2] != ELFMAG2 || ehdr.e_ident[EI_MAG3] != ELFMAG3) {
        fprintf(stderr, "%s is not an ELF file\n", argv[1]);
        close(fd);
        return EXIT_FAILURE;
    }

    Elf64_Phdr *phdr = malloc(ehdr.e_phnum * sizeof(Elf64_Phdr));
    if (phdr == NULL) {
        perror("malloc");
        close(fd);
        return EXIT_FAILURE;
    }

    if (pread(fd, phdr, ehdr.e_phnum * sizeof(Elf64_Phdr), ehdr.e_phoff) !=
        ehdr.e_phnum * sizeof(Elf64_Phdr)) {
        perror("pread");
        close(fd);
        free(phdr);
        return EXIT_FAILURE;
    }

    Elf64_Shdr *shdr = malloc(ehdr.e_shnum * sizeof(Elf64_Shdr));
    if (shdr == NULL) {
        perror("malloc");
        close(fd);
        free(phdr);
        return EXIT_FAILURE;
    }

    if (pread(fd, shdr, ehdr.e_shnum * sizeof(Elf64_Shdr), ehdr.e_shoff) !=
        ehdr.e_shnum * sizeof(Elf64_Shdr)) {
        perror("pread");
        close(fd);
        free(phdr);
        free(shdr);
        return EXIT_FAILURE;
    }

    char *strtab = malloc(shdr[ehdr.e_shstrndx].sh_size);
    if (strtab == NULL) {
        perror("malloc");
        close(fd);
        free(phdr);
        free(shdr);
        return EXIT_FAILURE;
    }

    if (pread(fd, strtab, shdr[ehdr.e_shstrndx].sh_size,
              shdr[ehdr.e_shstrndx].sh_offset) != shdr[ehdr.e_shstrndx].sh_size) {
        perror("pread");
        close(fd);
        free(phdr);
        free(shdr);
        free(strtab);
        return EXIT_FAILURE;
    }

    for (int i = 0; i < ehdr.e_shnum; i++) {
        printf("%s (%d bytes):\n", strtab + shdr[i].sh_name, shdr[i].sh_size);
        for (int j = 0; j < shdr[i].sh_size; j++) {
            printf("%02x ", ((unsigned char *)shdr[i].sh_addr)[j]);
        }
        printf("\n");
    }

    close(fd);
    free(phdr);
    free(shdr);
    free(strtab);

    return EXIT_SUCCESS;
}