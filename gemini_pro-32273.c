//GEMINI-pro DATASET v1.0 Category: Checksum Calculator ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PAGE_SIZE 4096
#define MAX_PAGES 1024

typedef unsigned char byte;

byte memory[MAX_PAGES][PAGE_SIZE];
byte checksum[MAX_PAGES];

void init_memory() {
  for (int i = 0; i < MAX_PAGES; i++) {
    for (int j = 0; j < PAGE_SIZE; j++) {
      memory[i][j] = rand() % 256;
    }
  }
}

void calculate_checksum() {
  for (int i = 0; i < MAX_PAGES; i++) {
    checksum[i] = 0;
    for (int j = 0; j < PAGE_SIZE; j++) {
      checksum[i] += memory[i][j];
    }
  }
}

void print_memory() {
  for (int i = 0; i < MAX_PAGES; i++) {
    printf("Page %d:\n", i);
    for (int j = 0; j < 16; j++) {
      for (int k = 0; k < 16; k++) {
        printf("%02x ", memory[i][j * 16 + k]);
      }
      printf("\n");
    }
  }
}

void print_checksum() {
  printf("Checksum:\n");
  for (int i = 0; i < MAX_PAGES; i++) {
    printf("%02x ", checksum[i]);
  }
  printf("\n");
}

int main() {
  init_memory();
  calculate_checksum();
  print_memory();
  print_checksum();
  return 0;
}