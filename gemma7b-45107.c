//Gemma-7B DATASET v1.0 Category: Antivirus scanner ; Style: complex
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <unistd.h>
#include <dirent.h>
#include <sys/file.h>
#include <spawn.h>

#define MAX_DIR_ENTRIES 1024

typedef struct VirusScanEntry {
  char filename[256];
  int isInfected;
  struct VirusScanEntry* next;
} VirusScanEntry;

VirusScanEntry* scanDirectory(char* dirPath) {
  DIR* dir;
  struct dirent* ent;
  VirusScanEntry* head = NULL;

  dir = opendir(dirPath);
  if (!dir) {
    return NULL;
  }

  while ((ent = readdir(dir)) != NULL) {
    if (ent->d_type == DT_REG) {
      VirusScanEntry* newEntry = malloc(sizeof(VirusScanEntry));
      strcpy(newEntry->filename, ent->d_name);
      newEntry->isInfected = 0;
      newEntry->next = head;
      head = newEntry;
    }
  }

  closedir(dir);
  return head;
}

int main() {
  VirusScanEntry* entries = scanDirectory("/home/user/mydirectory");

  for (VirusScanEntry* entry = entries; entry; entry = entry->next) {
    printf("Filename: %s, Infected: %d\n", entry->filename, entry->isInfected);
  }

  return 0;
}