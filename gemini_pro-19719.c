//GEMINI-pro DATASET v1.0 Category: Checksum Calculator ; Style: creative
#include <stdio.h>
#include <inttypes.h>

#define CHUNKSIZE 1024

typedef uint8_t byte;
typedef uint32_t checksum_t;

static const checksum_t CHECKSUM_INIT = 0xFFFFFFFF;

checksum_t checksum(const byte *data, size_t size) {
  checksum_t cksum = CHECKSUM_INIT;
  for (size_t i = 0; i < size; i++) {
    cksum ^= data[i];
    cksum = (cksum >> 8) | (cksum << 24);
  }
  return ~cksum;
}

int main(int argc, char **argv) {
  if (argc != 2) {
    fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
    return 1;
  }

  FILE *f = fopen(argv[1], "rb");
  if (!f) {
    perror("fopen");
    return 1;
  }

  byte buf[CHUNKSIZE];
  size_t n;
  checksum_t cksum = CHECKSUM_INIT;

  while ((n = fread(buf, 1, CHUNKSIZE, f)) > 0) {
    cksum = checksum(buf, n);
  }

  if (ferror(f)) {
    perror("fread");
    fclose(f);
    return 1;
  }

  fclose(f);

  printf("Checksum: %" PRIx32 "\n", cksum);

  return 0;
}