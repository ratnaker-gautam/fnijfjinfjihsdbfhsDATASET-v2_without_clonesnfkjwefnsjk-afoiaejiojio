//GEMINI-pro DATASET v1.0 Category: Image Classification system ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CLASSES 10
#define MAX_FEATURES 100

typedef struct {
  char *name;
  float features[MAX_FEATURES];
} Image;

typedef struct {
  char *name;
  int class;
} Label;

Image *load_image(const char *filename) {
  FILE *fp = fopen(filename, "r");
  if (fp == NULL) {
    fprintf(stderr, "Error: could not open file %s\n", filename);
    return NULL;
  }

  Image *image = malloc(sizeof(Image));
  if (image == NULL) {
    fprintf(stderr, "Error: could not allocate memory for image\n");
    fclose(fp);
    return NULL;
  }

  char line[1024];
  if (fgets(line, sizeof(line), fp) == NULL) {
    fprintf(stderr, "Error: could not read first line of file %s\n", filename);
    fclose(fp);
    free(image);
    return NULL;
  }

  char *name = strtok(line, " ");
  if (name == NULL) {
    fprintf(stderr, "Error: could not parse name from first line of file %s\n", filename);
    fclose(fp);
    free(image);
    return NULL;
  }

  image->name = strdup(name);
  if (image->name == NULL) {
    fprintf(stderr, "Error: could not allocate memory for image name\n");
    fclose(fp);
    free(image);
    return NULL;
  }

  int i = 0;
  while (fgets(line, sizeof(line), fp) != NULL) {
    char *feature = strtok(line, " ");
    if (feature == NULL) {
      fprintf(stderr, "Error: could not parse feature from line %d of file %s\n", i + 1, filename);
      fclose(fp);
      free(image->name);
      free(image);
      return NULL;
    }

    image->features[i] = atof(feature);
    i++;
  }

  fclose(fp);

  return image;
}

Label *load_label(const char *filename) {
  FILE *fp = fopen(filename, "r");
  if (fp == NULL) {
    fprintf(stderr, "Error: could not open file %s\n", filename);
    return NULL;
  }

  Label *label = malloc(sizeof(Label));
  if (label == NULL) {
    fprintf(stderr, "Error: could not allocate memory for label\n");
    fclose(fp);
    return NULL;
  }

  char line[1024];
  if (fgets(line, sizeof(line), fp) == NULL) {
    fprintf(stderr, "Error: could not read first line of file %s\n", filename);
    fclose(fp);
    free(label);
    return NULL;
  }

  char *name = strtok(line, " ");
  if (name == NULL) {
    fprintf(stderr, "Error: could not parse name from first line of file %s\n", filename);
    fclose(fp);
    free(label);
    return NULL;
  }

  label->name = strdup(name);
  if (label->name == NULL) {
    fprintf(stderr, "Error: could not allocate memory for label name\n");
    fclose(fp);
    free(label);
    return NULL;
  }

  if (fgets(line, sizeof(line), fp) == NULL) {
    fprintf(stderr, "Error: could not read second line of file %s\n", filename);
    fclose(fp);
    free(label->name);
    free(label);
    return NULL;
  }

  label->class = atoi(line);

  fclose(fp);

  return label;
}

int main(int argc, char **argv) {
  if (argc != 3) {
    fprintf(stderr, "Usage: %s <image> <label>\n", argv[0]);
    return EXIT_FAILURE;
  }

  Image *image = load_image(argv[1]);
  if (image == NULL) {
    return EXIT_FAILURE;
  }

  Label *label = load_label(argv[2]);
  if (label == NULL) {
    free(image);
    return EXIT_FAILURE;
  }

  // Insert your image classification code here.

  free(image->name);
  free(image);
  free(label->name);
  free(label);

  return EXIT_SUCCESS;
}