//Gemma-7B DATASET v1.0 Category: RAM usage monitor ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/stat.h>
#include <string.h>

#define RED "red"
#define GREEN "green"
#define YELLOW "yellow"

int main() {
  system("clear");
  char* ram_usage = "/proc/meminfo";
  FILE* ram_file = fopen(ram_usage, "r");
  char line[1024];
  char* p, *q;
  int total_mem = 0, free_mem = 0, used_mem = 0;

  if (ram_file) {
    while (fgets(line, 1024, ram_file) != NULL) {
      p = strstr(line, "MemTotal:");
      q = strstr(line, "MemFree:");

      if (p) {
        total_mem = atoi(p + 11);
      }

      if (q) {
        free_mem = atoi(q + 8);
      }

      used_mem = total_mem - free_mem;
    }

    fclose(ram_file);
  }

  system("clear");

  printf("RAM Usage Monitor\n");
  printf("-------------------------\n");
  printf("Total Memory: %d KB\n", total_mem);
  printf("Free Memory: %d KB\n", free_mem);
  printf("Used Memory: %d KB\n", used_mem);

  if (total_mem - free_mem > 80) {
    printf("RAM Usage: %s\n", RED);
  } else if (total_mem - free_mem > 60) {
    printf("RAM Usage: %s\n", YELLOW);
  } else {
    printf("RAM Usage: %s\n", GREEN);
  }

  return 0;
}