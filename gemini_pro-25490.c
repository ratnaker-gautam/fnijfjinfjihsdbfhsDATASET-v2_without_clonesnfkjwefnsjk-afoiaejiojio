//GEMINI-pro DATASET v1.0 Category: Image Steganography ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 512

typedef struct {
  unsigned char r;
  unsigned char g;
  unsigned char b;
} pixel;

typedef struct {
  int width;
  int height;
  pixel **data;
} image;

image *read_image(char *filename) {
  int i, j;
  FILE *fp = fopen(filename, "rb");
  if (!fp) {
    perror("fopen");
    return NULL;
  }

  image *img = malloc(sizeof(image));
  if (!img) {
    perror("malloc");
    fclose(fp);
    return NULL;
  }

  fscanf(fp, "%d %d", &img->width, &img->height);

  img->data = malloc(sizeof(pixel *) * img->height);
  if (!img->data) {
    perror("malloc");
    fclose(fp);
    free(img);
    return NULL;
  }

  for (i = 0; i < img->height; i++) {
    img->data[i] = malloc(sizeof(pixel) * img->width);
    if (!img->data[i]) {
      perror("malloc");
      fclose(fp);
      for (j = 0; j < i; j++) {
        free(img->data[j]);
      }
      free(img->data);
      free(img);
      return NULL;
    }

    for (j = 0; j < img->width; j++) {
      fscanf(fp, "%hhu %hhu %hhu", &img->data[i][j].r, &img->data[i][j].g,
             &img->data[i][j].b);
    }
  }

  fclose(fp);

  return img;
}

void write_image(char *filename, image *img) {
  int i, j;
  FILE *fp = fopen(filename, "wb");
  if (!fp) {
    perror("fopen");
    return;
  }

  fprintf(fp, "%d %d\n", img->width, img->height);

  for (i = 0; i < img->height; i++) {
    for (j = 0; j < img->width; j++) {
      fprintf(fp, "%d %d %d\n", img->data[i][j].r, img->data[i][j].g,
              img->data[i][j].b);
    }
  }

  fclose(fp);
}

void hide_message(image *img, char *message) {
  int i, j, k;
  int len = strlen(message);

  for (i = 0, k = 0; i < img->height && k < len; i++) {
    for (j = 0; j < img->width && k < len; j++) {
      img->data[i][j].r &= 0xFE;
      img->data[i][j].r |= (message[k] >> 7) & 0x01;

      img->data[i][j].g &= 0xFE;
      img->data[i][j].g |= (message[k] >> 6) & 0x01;

      img->data[i][j].b &= 0xFE;
      img->data[i][j].b |= (message[k] >> 5) & 0x01;

      k++;
    }
  }
}

char *extract_message(image *img) {
  int i, j, k;
  char *message = malloc(MAX_SIZE);
  if (!message) {
    perror("malloc");
    return NULL;
  }

  for (i = 0, k = 0; i < img->height; i++) {
    for (j = 0; j < img->width; j++) {
      message[k] = (img->data[i][j].r & 0x01) << 7;
      message[k] |= (img->data[i][j].g & 0x01) << 6;
      message[k] |= (img->data[i][j].b & 0x01) << 5;

      k++;
    }
  }

  message[k] = '\0';

  return message;
}

int main(int argc, char **argv) {
  if (argc != 4) {
    fprintf(stderr, "Usage: %s <input> <message> <output>\n", argv[0]);
    return 1;
  }

  image *img = read_image(argv[1]);
  if (!img) {
    fprintf(stderr, "Error reading image\n");
    return 1;
  }

  hide_message(img, argv[2]);

  write_image(argv[3], img);

  char *message = extract_message(img);
  if (!message) {
    fprintf(stderr, "Error extracting message\n");
    return 1;
  }

  printf("Message: %s\n", message);

  free(message);
  free_image(img);

  return 0;
}

void free_image(image *img) {
  int i;
  for (i = 0; i < img->height; i++) {
    free(img->data[i]);
  }
  free(img->data);
  free(img);
}