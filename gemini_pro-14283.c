//GEMINI-pro DATASET v1.0 Category: Color Code Converter ; Style: asynchronous
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct {
  char *name;
  int r, g, b;
} color_t;

typedef struct {
  color_t *colors;
  size_t count;
  size_t capacity;
} color_database_t;

color_database_t *color_database_new(void) {
  color_database_t *db = malloc(sizeof(color_database_t));
  if (db == NULL) {
    return NULL;
  }

  db->count = 0;
  db->capacity = 10;
  db->colors = malloc(sizeof(color_t) * db->capacity);
  if (db->colors == NULL) {
    free(db);
    return NULL;
  }

  return db;
}

void color_database_free(color_database_t *db) {
  for (size_t i = 0; i < db->count; i++) {
    free(db->colors[i].name);
  }
  free(db->colors);
  free(db);
}

bool color_database_add(color_database_t *db, char *name, int r, int g, int b) {
  if (db->count == db->capacity) {
    size_t new_capacity = db->capacity * 2;
    color_t *new_colors = realloc(db->colors, sizeof(color_t) * new_capacity);
    if (new_colors == NULL) {
      return false;
    }

    db->colors = new_colors;
    db->capacity = new_capacity;
  }

  db->colors[db->count].name = malloc(strlen(name) + 1);
  if (db->colors[db->count].name == NULL) {
    return false;
  }

  strcpy(db->colors[db->count].name, name);
  db->colors[db->count].r = r;
  db->colors[db->count].g = g;
  db->colors[db->count].b = b;
  db->count++;

  return true;
}

color_t *color_database_find_by_name(color_database_t *db, char *name) {
  for (size_t i = 0; i < db->count; i++) {
    if (strcmp(db->colors[i].name, name) == 0) {
      return &db->colors[i];
    }
  }

  return NULL;
}

color_t *color_database_find_by_rgb(color_database_t *db, int r, int g, int b) {
  for (size_t i = 0; i < db->count; i++) {
    if (db->colors[i].r == r && db->colors[i].g == g && db->colors[i].b == b) {
      return &db->colors[i];
    }
  }

  return NULL;
}

int main(void) {
  color_database_t *db = color_database_new();
  if (db == NULL) {
    fprintf(stderr, "Could not create color database\n");
    return EXIT_FAILURE;
  }

  if (!color_database_add(db, "red", 255, 0, 0)) {
    fprintf(stderr, "Could not add red to color database\n");
    color_database_free(db);
    return EXIT_FAILURE;
  }

  if (!color_database_add(db, "green", 0, 255, 0)) {
    fprintf(stderr, "Could not add green to color database\n");
    color_database_free(db);
    return EXIT_FAILURE;
  }

  if (!color_database_add(db, "blue", 0, 0, 255)) {
    fprintf(stderr, "Could not add blue to color database\n");
    color_database_free(db);
    return EXIT_FAILURE;
  }

  if (!color_database_add(db, "yellow", 255, 255, 0)) {
    fprintf(stderr, "Could not add yellow to color database\n");
    color_database_free(db);
    return EXIT_FAILURE;
  }

  if (!color_database_add(db, "magenta", 255, 0, 255)) {
    fprintf(stderr, "Could not add magenta to color database\n");
    color_database_free(db);
    return EXIT_FAILURE;
  }

  if (!color_database_add(db, "cyan", 0, 255, 255)) {
    fprintf(stderr, "Could not add cyan to color database\n");
    color_database_free(db);
    return EXIT_FAILURE;
  }

  if (!color_database_add(db, "black", 0, 0, 0)) {
    fprintf(stderr, "Could not add black to color database\n");
    color_database_free(db);
    return EXIT_FAILURE;
  }

  if (!color_database_add(db, "white", 255, 255, 255)) {
    fprintf(stderr, "Could not add white to color database\n");
    color_database_free(db);
    return EXIT_FAILURE;
  }

  color_t *color = color_database_find_by_name(db, "red");
  if (color == NULL) {
    fprintf(stderr, "Could not find red in color database\n");
    color_database_free(db);
    return EXIT_FAILURE;
  }

  printf("Red is RGB(%d, %d, %d)\n", color->r, color->g, color->b);

  color = color_database_find_by_rgb(db, 255, 0, 0);
  if (color == NULL) {
    fprintf(stderr, "Could not find RGB(255, 0, 0) in color database\n");
    color_database_free(db);
    return EXIT_FAILURE;
  }

  printf("RGB(255, 0, 0) is %s\n", color->name);

  color_database_free(db);
  return EXIT_SUCCESS;
}