//GEMINI-pro DATASET v1.0 Category: Antivirus scanner ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VIRUS_SIZE 1024

typedef struct {
  char *name;
  unsigned char *signature;
  int size;
} Virus;

Virus viruses[] = {
  { "Virus A", "\x00\x00\x00\x01", 4 },
  { "Virus B", "\x00\x00\x00\x02", 4 },
  { "Virus C", "\x00\x00\x00\x03", 4 },
};

int num_viruses = sizeof(viruses) / sizeof(Virus);

int scan_file(FILE *fp, Virus *virus) {
  unsigned char buffer[MAX_VIRUS_SIZE];
  size_t bytes_read;

  while ((bytes_read = fread(buffer, 1, virus->size, fp)) > 0) {
    if (memcmp(buffer, virus->signature, virus->size) == 0) {
      return 1;
    }
  }

  return 0;
}

int main(int argc, char **argv) {
  if (argc < 2) {
    printf("Usage: %s <filename>\n", argv[0]);
    return 1;
  }

  FILE *fp = fopen(argv[1], "rb");
  if (fp == NULL) {
    perror("fopen");
    return 1;
  }

  for (int i = 0; i < num_viruses; i++) {
    if (scan_file(fp, &viruses[i])) {
      printf("File %s is infected with %s\n", argv[1], viruses[i].name);
      fclose(fp);
      return 1;
    }
  }

  printf("File %s is clean\n", argv[1]);
  fclose(fp);
  return 0;
}