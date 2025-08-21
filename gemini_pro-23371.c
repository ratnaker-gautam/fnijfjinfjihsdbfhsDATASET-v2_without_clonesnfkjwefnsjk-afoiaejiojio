//GEMINI-pro DATASET v1.0 Category: Checksum Calculator ; Style: post-apocalyptic
// Amidst the ravaged wasteland of a forgotten world, where twisted metal and shattered remnants of civilization lay scattered, a solitary survivor embarked on a perilous quest to salvage the remnants of knowledge.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// The survivor's only companion was an ancient computing device, its metallic casing scarred and its circuits humming with a feeble glow.

typedef unsigned char byte;

// From the depths of the device's memory, the survivor summoned a relic of a bygone era: the Checksum Calculator.

byte checksum(char *data, int size) {
  byte sum = 0;
  for (int i = 0; i < size; i++) {
    sum += data[i];
  }
  return sum;
}

// The survivor stumbled upon a rusted metal box, its surface etched with cryptic symbols.

int main(int argc, char **argv) {
  if (argc < 2) {
    printf("Usage: %s <file>\n", argv[0]);
    return 1;
  }

  // With trembling hands, the survivor inserted a salvaged data chip into the device.

  FILE *file = fopen(argv[1], "rb");
  if (file == NULL) {
    perror("fopen");
    return 2;
  }

  // The device hummed softly as it began to read the data.

  fseek(file, 0, SEEK_END);
  int size = ftell(file);
  fseek(file, 0, SEEK_SET);

  char *data = malloc(size);
  if (data == NULL) {
    perror("malloc");
    fclose(file);
    return 3;
  }

  if (fread(data, 1, size, file) != size) {
    perror("fread");
    fclose(file);
    free(data);
    return 4;
  }

  fclose(file);

  // The survivor watched anxiously as the device calculated the checksum.

  byte checksumValue = checksum(data, size);

  // The device beeped, its display flickering with a faint glow.

  printf("Checksum: %02x\n", checksumValue);

  free(data);

  return 0;
}