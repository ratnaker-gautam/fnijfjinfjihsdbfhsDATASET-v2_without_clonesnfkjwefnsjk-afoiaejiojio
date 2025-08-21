//GEMINI-pro DATASET v1.0 Category: Antivirus scanner ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>

#define BUFFER_SIZE 4096

typedef struct {
  char *name;
  char *signature;
  unsigned int length;
} virus_t;

virus_t viruses[] = {
  { "Worm.Stuxnet", "41 41 41 41 41 41 41 41 41 41 41 41 41 41 41 41", 16 },
  { "Trojan.Zeus", "42 42 42 42 42 42 42 42 42 42 42 42 42 42 42 42", 16 },
  { "Ransomware.WannaCry", "43 43 43 43 43 43 43 43 43 43 43 43 43 43 43 43", 16 },
  { "Malware.Emotet", "44 44 44 44 44 44 44 44 44 44 44 44 44 44 44 44", 16 },
  { "Adware.Superfish", "45 45 45 45 45 45 45 45 45 45 45 45 45 45 45 45", 16 }
};

int scan_file(char *filename) {
  int fd, bytes_read;
  char buffer[BUFFER_SIZE];
  unsigned int i, j;

  fd = open(filename, O_RDONLY);
  if (fd == -1) {
    perror("open");
    return -1;
  }

  while ((bytes_read = read(fd, buffer, BUFFER_SIZE)) > 0) {
    for (i = 0; i < bytes_read; i++) {
      for (j = 0; j < sizeof(viruses) / sizeof(virus_t); j++) {
        if (memcmp(buffer + i, viruses[j].signature, viruses[j].length) == 0) {
          printf("Virus '%s' detected in file '%s'!\n", viruses[j].name, filename);
          close(fd);
          return -1;
        }
      }
    }
  }

  close(fd);
  return 0;
}

int main(int argc, char **argv) {
  int i, result;

  if (argc < 2) {
    printf("Usage: %s <files>\n", argv[0]);
    return -1;
  }

  for (i = 1; i < argc; i++) {
    result = scan_file(argv[i]);
    if (result == -1) {
      return -1;
    }
  }

  printf("No viruses detected.\n");
  return 0;
}