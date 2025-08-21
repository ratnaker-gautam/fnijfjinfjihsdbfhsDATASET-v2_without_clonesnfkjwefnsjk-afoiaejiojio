//GEMINI-pro DATASET v1.0 Category: Cryptographic hash function ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define SHA256_BLOCK_SIZE 512

typedef struct {
  uint32_t state[8];
  uint64_t total_length;
  uint8_t buffer[SHA256_BLOCK_SIZE];
  uint8_t buffer_length;
} sha256_context;

void sha256_init(sha256_context *ctx) {
  ctx->state[0] = 0x6a09e667;
  ctx->state[1] = 0xbb67ae85;
  ctx->state[2] = 0x3c6ef372;
  ctx->state[3] = 0xa54ff53a;
  ctx->state[4] = 0x510e527f;
  ctx->state[5] = 0x9b05688c;
  ctx->state[6] = 0x1f83d9ab;
  ctx->state[7] = 0x5be0cd19;
  ctx->total_length = 0;
  ctx->buffer_length = 0;
}

void sha256_update(sha256_context *ctx, const uint8_t *data, size_t data_length) {
  ctx->total_length += data_length;

  while (data_length > 0) {
    size_t bytes_to_copy = SHA256_BLOCK_SIZE - ctx->buffer_length;
    if (bytes_to_copy > data_length) {
      bytes_to_copy = data_length;
    }
    memcpy(ctx->buffer + ctx->buffer_length, data, bytes_to_copy);
    ctx->buffer_length += bytes_to_copy;
    data += bytes_to_copy;
    data_length -= bytes_to_copy;

    if (ctx->buffer_length == SHA256_BLOCK_SIZE) {
      sha256_transform(ctx->state, ctx->buffer);
      ctx->buffer_length = 0;
    }
  }
}

void sha256_final(sha256_context *ctx, uint8_t *digest) {
  uint64_t total_length_bits = ctx->total_length * 8;

  ctx->buffer[ctx->buffer_length++] = 0x80;

  while (ctx->buffer_length < SHA256_BLOCK_SIZE - 8) {
    ctx->buffer[ctx->buffer_length++] = 0x00;
  }

  for (int i = 0; i < 8; i++) {
    ctx->buffer[SHA256_BLOCK_SIZE - 8 + i] = (total_length_bits >> (8 * i)) & 0xff;
  }

  sha256_transform(ctx->state, ctx->buffer);

  for (int i = 0; i < 32; i++) {
    digest[i] = (ctx->state[i >> 2] >> (8 * (i & 3))) & 0xff;
  }
}

void sha256_transform(uint32_t *state, const uint8_t *block) {
  uint32_t w[64];

  // Copy the block into the local workspace
  for (int i = 0; i < 16; i++) {
    w[i] = (block[i * 4 + 0] << 24) |
           (block[i * 4 + 1] << 16) |
           (block[i * 4 + 2] << 8) |
           (block[i * 4 + 3]);
  }

  // Extend the 16-word block into 64-word block
  for (int i = 16; i < 64; i++) {
    uint32_t s0 = (w[i - 15] >> 7) | (w[i - 15] << 25);
    uint32_t s1 = (w[i - 2] >> 17) | (w[i - 2] << 15);
    w[i] = (w[i - 16] + s0 + w[i - 7] + s1) & 0xffffffff;
  }

  uint32_t a = state[0];
  uint32_t b = state[1];
  uint32_t c = state[2];
  uint32_t d = state[3];
  uint32_t e = state[4];
  uint32_t f = state[5];
  uint32_t g = state[6];
  uint32_t h = state[7];

  for (int i = 0; i < 64; i++) {
    uint32_t s0 = (a >> 2) | (a << 30);
    uint32_t s1 = (e >> 13) | (e << 19);
    uint32_t ch = (e & f) ^ (~e & g);
    uint32_t maj = (a & b) ^ (a & c) ^ (b & c);
    uint32_t temp1 = h + s1 + ch + w[i] + 0x428a2f98;
    uint32_t temp2 = s0 + maj;
    h = g;
    g = f;
    f = e;
    e = d + temp1;
    d = c;
    c = b;
    b = a;
    a = temp1 + temp2;
  }

  state[0] += a;
  state[1] += b;
  state[2] += c;
  state[3] += d;
  state[4] += e;
  state[5] += f;
  state[6] += g;
  state[7] += h;
}

int main(int argc, char **argv) {
  if (argc != 2) {
    fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
    exit(1);
  }

  FILE *fp = fopen(argv[1], "rb");
  if (fp == NULL) {
    perror("fopen");
    exit(1);
  }

  sha256_context ctx;
  sha256_init(&ctx);

  uint8_t buffer[4096];
  size_t bytes_read;
  while ((bytes_read = fread(buffer, 1, sizeof(buffer), fp)) > 0) {
    sha256_update(&ctx, buffer, bytes_read);
  }

  if (ferror(fp)) {
    perror("fread");
    exit(1);
  }

  fclose(fp);

  uint8_t digest[32];
  sha256_final(&ctx, digest);

  printf("SHA-256 hash: ");
  for (int i = 0; i < 32; i++) {
    printf("%02x", digest[i]);
  }
  printf("\n");

  return 0;
}