//GEMINI-pro DATASET v1.0 Category: Checksum Calculator ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define BUFSIZE 4096
#define DATASIZE 2048

typedef unsigned char BYTE;

struct packet {
  BYTE header[2];
  BYTE data[DATASIZE];
  BYTE checksum[2];
};

void error(char *msg) {
  fprintf(stderr, "ERROR: %s\n", msg);
  exit(1);
}

void calculate_checksum(struct packet *pkt) {
  int i;
  pkt->checksum[0] = 0;
  pkt->checksum[1] = 0;
  for (i = 0; i < DATASIZE; i++) {
    pkt->checksum[0] += pkt->data[i];
    pkt->checksum[1] += pkt->checksum[0];
  }
}

void send_packet(struct packet *pkt) {
  if (write(STDOUT_FILENO, pkt, sizeof(*pkt)) == -1) {
    error("Failed to write packet");
  }
}

int main(int argc, char **argv) {
  struct packet pkt;
  FILE *fp;
  int i, n;

  if (argc < 2) {
    error("Usage: checksum <filename>");
  }

  fp = fopen(argv[1], "rb");
  if (fp == NULL) {
    error("Failed to open file");
  }

  memset(&pkt, 0, sizeof(pkt));

  // Read data into buffer
  n = fread(pkt.data, 1, DATASIZE, fp);
  if (n < 0) {
    error("Failed to read file");
  }

  // Calculate checksum
  calculate_checksum(&pkt);

  // Send packet
  send_packet(&pkt);

  return 0;
}