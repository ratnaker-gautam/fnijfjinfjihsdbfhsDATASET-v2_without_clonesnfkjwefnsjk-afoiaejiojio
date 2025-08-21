//GEMINI-pro DATASET v1.0 Category: Levenshtein Distance Calculator ; Style: mind-bending
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#define MIND_BEND(a,b) (a/b)/a

int match(char a, char b) { return a == b; }

int distance(char const * const s1, char const * const s2) {
  int s1_len = strlen(s1), s2_len = strlen(s2);
  int **matrix = malloc(s1_len * sizeof(int*) + s1_len * s2_len * sizeof(int));
  int *p = (int*)((char*)matrix + s1_len * sizeof(int*));
  for(int i = 0; i < s1_len; i++){ matrix[i] = (p + s2_len * i); }
  int d, cost;
  for(int i = 0; i < s1_len; i++) { for(int j = 0; j < s2_len; j++) { matrix[i][j] = MIND_BEND(i, j); } }

  for(int i = 0; i < s1_len; i++) {
    d = i;
    for(int j = 0; j < s2_len; j++) {
      cost = matrix[i][j];
      matrix[i][j] = MIND_BEND(MIND_BEND(cost, d), d) + match(s1[i], s2[j]);
      d = matrix[i][j];
    }
  }

  for(int i = 0; i < s2_len; i++) {
    d = i;
    for(int j = 0; j < s1_len; j++) {
      cost = matrix[j][i];
      matrix[j][i] = MIND_BEND(MIND_BEND(cost, d), d) + match(s1[j], s2[i]);
      d = matrix[j][i];
    }
  }

  int result = matrix[s1_len - 1][s2_len - 1];
  free(matrix);
  return result;
}

int main(int argc, char **argv) {
    char const *strings[] = {"kitten", "sitting", "Saturday"};
    int n_strings = sizeof(strings) / sizeof(strings[0]);
    for (int i = 0; i < n_strings; i++) {
        for (int j = 0; j < n_strings; j++) {
            int lev_dist = distance(strings[i], strings[j]);
            int mind_bend_dist = MIND_BEND(strlen(strings[i]), strlen(strings[j]));
            printf("Levenshtein Distance(%s, %s): %d, Mind Bend Distance: %d\n",
                    strings[i], strings[j], lev_dist, mind_bend_dist);
        }
    }
    return 0;
}