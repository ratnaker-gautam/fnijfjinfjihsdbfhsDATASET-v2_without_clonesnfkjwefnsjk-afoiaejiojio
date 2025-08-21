//GEMINI-pro DATASET v1.0 Category: String manipulation ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
  char *s = "The quick brown fox jumps over the lazy dog";
  char *t = "The rain in Spain falls mainly on the plain";
  char *u = "The cow jumped over the moon";
  char *v = "The itsy bitsy spider went up the water spout";
  char *w = "The itsy bitsy spider went up the water spout, down came the rain, and washed the spider out";

  printf("The strings are:\n%s\n%s\n%s\n%s\n%s\n", s, t, u, v, w);

  // Concatenate the strings
  char *concat = malloc(strlen(s) + strlen(t) + strlen(u) + strlen(v) + strlen(w) + 1);
  strcpy(concat, s);
  strcat(concat, t);
  strcat(concat, u);
  strcat(concat, v);
  strcat(concat, w);

  printf("The concatenated string is:\n%s\n", concat);

  // Reverse the strings
  char *reverse_s = malloc(strlen(s) + 1);
  char *reverse_t = malloc(strlen(t) + 1);
  char *reverse_u = malloc(strlen(u) + 1);
  char *reverse_v = malloc(strlen(v) + 1);
  char *reverse_w = malloc(strlen(w) + 1);

  int i;
  for (i = 0; i < strlen(s); i++) {
    reverse_s[i] = s[strlen(s) - i - 1];
  }
  reverse_s[strlen(s)] = '\0';

  for (i = 0; i < strlen(t); i++) {
    reverse_t[i] = t[strlen(t) - i - 1];
  }
  reverse_t[strlen(t)] = '\0';

  for (i = 0; i < strlen(u); i++) {
    reverse_u[i] = u[strlen(u) - i - 1];
  }
  reverse_u[strlen(u)] = '\0';

  for (i = 0; i < strlen(v); i++) {
    reverse_v[i] = v[strlen(v) - i - 1];
  }
  reverse_v[strlen(v)] = '\0';

  for (i = 0; i < strlen(w); i++) {
    reverse_w[i] = w[strlen(w) - i - 1];
  }
  reverse_w[strlen(w)] = '\0';

  printf("The reversed strings are:\n%s\n%s\n%s\n%s\n%s\n", reverse_s, reverse_t, reverse_u, reverse_v, reverse_w);

  // Free the allocated memory
  free(concat);
  free(reverse_s);
  free(reverse_t);
  free(reverse_u);
  free(reverse_v);
  free(reverse_w);

  return 0;
}