//GEMINI-pro DATASET v1.0 Category: Image Steganography ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  unsigned char r, g, b;
} pixel;

unsigned char *read_image(const char *filename, int *width, int *height) {
  FILE *fp = fopen(filename, "rb");
  if (!fp) {
    perror("fopen");
    return NULL;
  }

  unsigned char header[54];
  if (fread(header, 1, 54, fp) != 54) {
    perror("fread");
    fclose(fp);
    return NULL;
  }

  if (header[0] != 'B' || header[1] != 'M') {
    fprintf(stderr, "Not a BMP file\n");
    fclose(fp);
    return NULL;
  }

  *width = *(int *)&header[18];
  *height = *(int *)&header[22];

  unsigned char *data = malloc(*width * *height * 3);
  if (!data) {
    perror("malloc");
    fclose(fp);
    return NULL;
  }

  if (fread(data, 1, *width * *height * 3, fp) != *width * *height * 3) {
    perror("fread");
    fclose(fp);
    return NULL;
  }

  fclose(fp);
  return data;
}

void write_image(const char *filename, int width, int height, unsigned char *data) {
  FILE *fp = fopen(filename, "wb");
  if (!fp) {
    perror("fopen");
    return;
  }

  unsigned char header[54] = {'B', 'M', 0, 0, 0, 0, 0, 0, 0, 0, 54, 0, 0, 0,
                              40, 0, 0, 0, (unsigned char)width, 0, 0, 0,
                              (unsigned char)(height), 0, 0, 0, 1, 0, 24, 0, 0, 0, 0,
                              0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                              0, 0, 0, 0};

  *(int *)&header[2] = 54 + width * height * 3;
  *(int *)&header[18] = width;
  *(int *)&header[22] = height;

  if (fwrite(header, 1, 54, fp) != 54) {
    perror("fwrite");
    fclose(fp);
    return;
  }

  if (fwrite(data, 1, width * height * 3, fp) != width * height * 3) {
    perror("fwrite");
    fclose(fp);
    return;
  }

  fclose(fp);
}

void hide_data(unsigned char *data, int width, int height,
              const char *secret_data) {
  int secret_data_len = strlen(secret_data);
  int i, j, k;

  for (i = 0; i < secret_data_len; i++) {
    for (j = 0; j < 8; j++) {
      int bit = secret_data[i] & (1 << j);
      for (k = 0; k < 3; k++) {
        data[(i * 8 + j) * width * height + k] &= ~1;
        data[(i * 8 + j) * width * height + k] |= bit;
      }
    }
  }
}

const char *extract_data(unsigned char *data, int width, int height) {
  int secret_data_len = 0;
  int i, j, k;

  for (i = 0; i < width * height * 3; i++) {
    if (!(i % 24)) {
      secret_data_len++;
    }
    if (!(i % 3)) {
      data[i] &= 1;
    }
  }

  char *secret_data = malloc(secret_data_len + 1);
  if (!secret_data) {
    perror("malloc");
    return NULL;
  }

  secret_data[secret_data_len] = '\0';

  for (i = 0; i < secret_data_len; i++) {
    for (j = 0; j < 8; j++) {
      for (k = 0; k < 3; k++) {
        secret_data[i] |= (data[((i * 8 + j) * width * height + k)] & 1)
                              << j;
      }
    }
  }

  return secret_data;
}

int main(int argc, char **argv) {
  if (argc != 4) {
    fprintf(stderr, "Usage: %s <input image> <output image> <secret data>\n", argv[0]);
    return EXIT_FAILURE;
  }

  int width, height;
  unsigned char *data = read_image(argv[1], &width, &height);
  if (!data) {
    return EXIT_FAILURE;
  }

  hide_data(data, width, height, argv[3]);

  write_image(argv[2], width, height, data);
  free(data);

  data = read_image(argv[2], &width, &height);
  if (!data) {
    return EXIT_FAILURE;
  }

  const char *secret_data = extract_data(data, width, height);
  if (!secret_data) {
    return EXIT_FAILURE;
  }

  printf("Extracted secret data: %s\n", secret_data);
  free(secret_data);
  free(data);

  return EXIT_SUCCESS;
}