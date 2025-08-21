//GEMINI-pro DATASET v1.0 Category: Metadata Extractor ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <elf.h>

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <elf_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *fp = fopen(argv[1], "rb");
    if (fp == NULL) {
        perror("fopen");
        return EXIT_FAILURE;
    }

    Elf64_Ehdr ehdr;
    if (fread(&ehdr, sizeof(ehdr), 1, fp) != 1) {
        perror("fread");
        fclose(fp);
        return EXIT_FAILURE;
    }

    if (ehdr.e_ident[EI_MAG0] != ELFMAG0 || ehdr.e_ident[EI_MAG1] != ELFMAG1 || ehdr.e_ident[EI_MAG2] != ELFMAG2 || ehdr.e_ident[EI_MAG3] != ELFMAG3) {
        fprintf(stderr, "Not an ELF file\n");
        fclose(fp);
        return EXIT_FAILURE;
    }

    printf("ELF header:\n");
    printf("  Magic: %02x %02x %02x %02x\n", ehdr.e_ident[EI_MAG0], ehdr.e_ident[EI_MAG1], ehdr.e_ident[EI_MAG2], ehdr.e_ident[EI_MAG3]);
    printf("  Class: %d\n", ehdr.e_ident[EI_CLASS]);
    printf("  Data: %d\n", ehdr.e_ident[EI_DATA]);
    printf("  Version: %d\n", ehdr.e_ident[EI_VERSION]);
    printf("  OS/ABI: %d\n", ehdr.e_ident[EI_OSABI]);
    printf("  ABI version: %d\n", ehdr.e_ident[EI_ABIVERSION]);
    printf("  Type: %d\n", ehdr.e_type);
    printf("  Machine: %d\n", ehdr.e_machine);
    printf("  Version: %d\n", ehdr.e_version);
    printf("  Entry point: %016lx\n", ehdr.e_entry);
    printf("  Program header offset: %d\n", ehdr.e_phoff);
    printf("  Section header offset: %d\n", ehdr.e_shoff);
    printf("  Flags: %08x\n", ehdr.e_flags);
    printf("  Header size: %d\n", ehdr.e_ehsize);
    printf("  Program header size: %d\n", ehdr.e_phentsize);
    printf("  Program header count: %d\n", ehdr.e_phnum);
    printf("  Section header size: %d\n", ehdr.e_shentsize);
    printf("  Section header count: %d\n", ehdr.e_shnum);
    printf("  String table index: %d\n", ehdr.e_shstrndx);

    Elf64_Shdr *shdr = malloc(ehdr.e_shentsize * ehdr.e_shnum);
    if (shdr == NULL) {
        perror("malloc");
        fclose(fp);
        return EXIT_FAILURE;
    }

    if (fseek(fp, ehdr.e_shoff, SEEK_SET) != 0) {
        perror("fseek");
        fclose(fp);
        return EXIT_FAILURE;
    }

    if (fread(shdr, ehdr.e_shentsize, ehdr.e_shnum, fp) != ehdr.e_shnum) {
        perror("fread");
        fclose(fp);
        return EXIT_FAILURE;
    }

    printf("Section headers:\n");
    for (int i = 0; i < ehdr.e_shnum; i++) {
        printf("  Section %d:\n", i);
        printf("    Name: %s\n", &argv[1][shdr[i].sh_name]);
        printf("    Type: %d\n", shdr[i].sh_type);
        printf("    Flags: %08x\n", shdr[i].sh_flags);
        printf("    Address: %016lx\n", shdr[i].sh_addr);
        printf("    Offset: %016lx\n", shdr[i].sh_offset);
        printf("    Size: %016lx\n", shdr[i].sh_size);
        printf("    Link: %d\n", shdr[i].sh_link);
        printf("    Info: %d\n", shdr[i].sh_info);
        printf("    Alignment: %d\n", shdr[i].sh_addralign);
        printf("    Entry size: %d\n", shdr[i].sh_entsize);
    }

    free(shdr);
    fclose(fp);
    return EXIT_SUCCESS;
}