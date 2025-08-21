//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
 
#define MAX_VIRUS_COUNT 100
#define MAX_VIRUS_NAME_LENGTH 256
#define MAX_FILE_NAME_LENGTH 512
 
typedef struct {
  char name[MAX_VIRUS_NAME_LENGTH];
  char signature[MAX_FILE_NAME_LENGTH];
} virus_t;
 
virus_t viruses[MAX_VIRUS_COUNT];
 
int virus_count = 0;
 
void add_virus(char *name, char *signature) {
  if (virus_count >= MAX_VIRUS_COUNT) {
    printf("Error: Maximum virus count reached.\n");
    return;
  }
  strcpy(viruses[virus_count].name, name);
  strcpy(viruses[virus_count].signature, signature);
  virus_count++;
}
 
void scan_file(FILE *file, virus_t *viruses, int virus_count) {
  char buffer[1024];
  int buffer_size;
  char *line;
  int line_number = 0;
  int virus_found = 0;
 
  while ((buffer_size = fread(buffer, sizeof(char), sizeof(buffer), file)) > 0) {
    line = buffer;
    while ((line = strchr(line, '\n'))) {
      *line = '\0';
      line++;
      line_number++;
      for (int i = 0; i < virus_count; i++) {
 
        if (strstr(line, viruses[i].signature)) {
          printf("Virus found on line %d: %s\n", line_number, viruses[i].name);
          virus_found = 1;
          break;
        }
 
      }
    }
    if (!feof(file)) {
      rewind(file);
      line = buffer;
    }
  }
 
  if (!virus_found) {
    printf("No viruses found.\n");
  }
}
 
int main(int argc, char *argv[]) {
  if (argc < 2) {
    printf("Usage: %s <file>\n", argv[0]);
    return 1;
  }
  FILE *file = fopen(argv[1], "r");
  if (!file) {
    printf("Error: Could not open file.\n");
    return 1;
  }
 
  add_virus("EICAR-Test-File", "X5O!P%@AP[4\\PZX54(P^)7CC)7}$EICAR-STANDARD-ANTIVIRUS-TEST-FILE!$H+H*");
  virus_count = 1;
 
  scan_file(file, viruses, virus_count);
 
  fclose(file);
  return 0;
}