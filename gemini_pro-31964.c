//GEMINI-pro DATASET v1.0 Category: Levenshtein Distance Calculator ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  char *str;
  int len;
} SurrealString;

void surreal_string_init(SurrealString *s, char *str) {
  s->str = strdup(str);
  s->len = strlen(s->str);
}

void surreal_string_free(SurrealString *s) {
  if (s->str != NULL) free(s->str);
}

int surreal_string_distance(SurrealString *s1, SurrealString *s2) {
  int **d;
  int i, j, cost;

  d = malloc((s1->len + 1) * sizeof(*d));
  for (i = 0; i <= s1->len; i++) {
    d[i] = malloc((s2->len + 1) * sizeof(**d));
  }

  for (i = 0; i <= s1->len; i++) {
    d[i][0] = i;
  }

  for (j = 0; j <= s2->len; j++) {
    d[0][j] = j;
  }

  for (i = 1; i <= s1->len; i++) {
    for (j = 1; j <= s2->len; j++) {
      if (s1->str[i - 1] == s2->str[j - 1]) {
        cost = 0;
      } else {
        cost = 1;
      }

      d[i][j] = minimum(
          d[i - 1][j] + 1,  // Deletion
          d[i][j - 1] + 1,  // Insertion
          d[i - 1][j - 1] + cost // Substitution
      );
    }
  }

  int distance = d[s1->len][s2->len];

  for (i = 0; i <= s1->len; i++) {
    free(d[i]);
  }

  free(d);

  return distance;
}

int minimum(int a, int b, int c) {
  if (a < b && a < c) {
    return a;
  } else if (b < c) {
    return b;
  } else {
    return c;
  }
}

int main(void) {
  SurrealString s1, s2;

  surreal_string_init(&s1, "Jabberwocky");
  surreal_string_init(&s2, "Galumphing");

  int distance = surreal_string_distance(&s1, &s2);

  printf("The surreal distance between '%s' and '%s' is %d.\n", s1.str, s2.str, distance);

  surreal_string_free(&s1);
  surreal_string_free(&s2);

  return 0;
}