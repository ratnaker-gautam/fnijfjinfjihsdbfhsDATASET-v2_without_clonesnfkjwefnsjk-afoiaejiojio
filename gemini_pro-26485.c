//GEMINI-pro DATASET v1.0 Category: RAM usage monitor ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

#define RAM_SEGMENTS 10
#define RAM_SIZE (RAM_SEGMENTS * 1024)
#define RAM_MASK (RAM_SIZE - 1)

uint8_t ram[RAM_SIZE];
uint32_t ram_usage[RAM_SEGMENTS];

void init_ram() {
  for (int i = 0; i < RAM_SIZE; i++) {
    ram[i] = 0;
  }
  for (int i = 0; i < RAM_SEGMENTS; i++) {
    ram_usage[i] = 0;
  }
}

void print_ram_usage() {
  printf("RAM usage:\n");
  for (int i = 0; i < RAM_SEGMENTS; i++) {
    printf("Segment %d: %d bytes\n", i, ram_usage[i]);
  }
}

void allocate_ram(int segment, int size) {
  if (segment < 0 || segment >= RAM_SEGMENTS) {
    printf("Invalid segment\n");
    return;
  }
  if (size < 0 || size > RAM_SIZE) {
    printf("Invalid size\n");
    return;
  }
  if (ram_usage[segment] + size > RAM_SIZE) {
    printf("Not enough RAM available\n");
    return;
  }
  ram_usage[segment] += size;
}

void free_ram(int segment, int size) {
  if (segment < 0 || segment >= RAM_SEGMENTS) {
    printf("Invalid segment\n");
    return;
  }
  if (size < 0 || size > RAM_SIZE) {
    printf("Invalid size\n");
    return;
  }
  if (ram_usage[segment] < size) {
    printf("Not enough RAM to free\n");
    return;
  }
  ram_usage[segment] -= size;
}

int main() {
  init_ram();
  print_ram_usage();
  allocate_ram(0, 1024);
  print_ram_usage();
  allocate_ram(1, 2048);
  print_ram_usage();
  free_ram(0, 512);
  print_ram_usage();
  free_ram(1, 1024);
  print_ram_usage();
  return 0;
}