//GEMINI-pro DATASET v1.0 Category: Metadata Extractor ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef __linux__
#include <elf.h>
#elif defined __APPLE__
#include <mach-o/loader.h>
#endif

#define MAX_SECT 100

typedef struct {
 char name[256];
 char type[256];
 char desc[512];
} MetaData;

typedef struct {
 char name[256];
 MetaData sect[MAX_SECT];
 int nsect;
} FileMetaData;

FileMetaData* get_file_metadata(const char* filepath) {
  // Open the file
  FILE* fp = fopen(filepath, "rb");
  if (!fp) {
    perror("fopen");
    return NULL;
  }

  // Read the file header
  #ifdef __linux__
  Elf64_Ehdr ehdr;
  fread(&ehdr, sizeof(ehdr), 1, fp);
  #elif defined __APPLE__
  mach_header_64 mh;
  fread(&mh, sizeof(mh), 1, fp);
  #endif

  // Get the number of sections
  int nsect = 0;
  #ifdef __linux__
  nsect = ehdr.e_shnum;
  #elif defined __APPLE__
  nsect = mh.ncmds;
  #endif

  // Read the sections
  FileMetaData* fmd = malloc(sizeof(FileMetaData));
  memset(fmd, 0, sizeof(FileMetaData));
  strcpy(fmd->name, filepath);
  fmd->nsect = nsect;
  for (int i = 0; i < nsect; i++) {
    #ifdef __linux__
    Elf64_Shdr shdr;
    fseek(fp, ehdr.e_shoff + i * sizeof(shdr), SEEK_SET);
    fread(&shdr, sizeof(shdr), 1, fp);
    strcpy(fmd->sect[i].name, shdr.sh_name);
    strcpy(fmd->sect[i].type, "ELF Section");
    sprintf(fmd->sect[i].desc, "Offset: 0x%08lx, Size: %ld", shdr.sh_offset,
            shdr.sh_size);
    #elif defined __APPLE__
    load_command lc;
    fseek(fp, mh.sizeofcmds + i * sizeof(lc), SEEK_SET);
    fread(&lc, sizeof(lc), 1, fp);
    strcpy(fmd->sect[i].name, lc.cmd);
    strcpy(fmd->sect[i].type, "Mach-O Segment");
    sprintf(fmd->sect[i].desc, "VM Addr: 0x%08lx, Size: %ld", lc.cmdsize,
            lc.cmdsize);
    #endif
  }

  // Close the file
  fclose(fp);

  return fmd;
}

void print_file_metadata(FileMetaData* fmd) {
  // Print the file name
  printf("File: %s\n", fmd->name);

  // Print the sections
  for (int i = 0; i < fmd->nsect; i++) {
    printf("  Section: %s\n", fmd->sect[i].name);
    printf("    Type: %s\n", fmd->sect[i].type);
    printf("    Desc: %s\n", fmd->sect[i].desc);
  }
}

int main(int argc, char** argv) {
  // Check the number of arguments
  if (argc != 2) {
    printf("Usage: %s <filepath>\n", argv[0]);
    return 1;
  }

  // Get the file metadata
  FileMetaData* fmd = get_file_metadata(argv[1]);
  if (!fmd) {
    return 1;
  }

  // Print the file metadata
  print_file_metadata(fmd);

  // Free the file metadata
  free(fmd);

  return 0;
}