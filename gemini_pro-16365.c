//GEMINI-pro DATASET v1.0 Category: Metadata Extractor ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <elf.h>

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <elf-file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *fp = fopen(argv[1], "rb");
    if (!fp) {
        perror("fopen");
        return EXIT_FAILURE;
    }

    Elf64_Ehdr ehdr;
    if (fread(&ehdr, sizeof(ehdr), 1, fp) != 1) {
        perror("fread");
        fclose(fp);
        return EXIT_FAILURE;
    }

    if (ehdr.e_ident[EI_MAG0] != ELFMAG0 ||
        ehdr.e_ident[EI_MAG1] != ELFMAG1 ||
        ehdr.e_ident[EI_MAG2] != ELFMAG2 ||
        ehdr.e_ident[EI_MAG3] != ELFMAG3) {
        fprintf(stderr, "%s is not an ELF file\n", argv[1]);
        fclose(fp);
        return EXIT_FAILURE;
    }

    printf("ELF header:\n");
    printf("  Magic:     %02x %02x %02x %02x\n",
           ehdr.e_ident[EI_MAG0], ehdr.e_ident[EI_MAG1],
           ehdr.e_ident[EI_MAG2], ehdr.e_ident[EI_MAG3]);
    printf("  Class:     %d\n", ehdr.e_ident[EI_CLASS]);
    printf("  Data:      %d\n", ehdr.e_ident[EI_DATA]);
    printf("  Version:   %d\n", ehdr.e_ident[EI_VERSION]);
    printf("  OS/ABI:    %d\n", ehdr.e_ident[EI_OSABI]);
    printf("  ABI version:%d\n", ehdr.e_ident[EI_ABIVERSION]);
    printf("  Type:      %d\n", ehdr.e_type);
    printf("  Machine:   %d\n", ehdr.e_machine);
    printf("  Version:   %d\n", ehdr.e_version);
    printf("  Entry point:%016lx\n", ehdr.e_entry);
    printf("  Start of PH:%016lx\n", ehdr.e_phoff);
    printf("  Start of SH:%016lx\n", ehdr.e_shoff);
    printf("  Flags:      %08lx\n", ehdr.e_flags);
    printf("  Size of EH: %d\n", ehdr.e_ehsize);
    printf("  Size of PH: %d\n", ehdr.e_phentsize);
    printf("  # of PH:    %d\n", ehdr.e_phnum);
    printf("  Size of SH: %d\n", ehdr.e_shentsize);
    printf("  # of SH:    %d\n", ehdr.e_shnum);
    printf("  SH string tbl idx: %d\n", ehdr.e_shstrndx);

    fclose(fp);

    return EXIT_SUCCESS;
}