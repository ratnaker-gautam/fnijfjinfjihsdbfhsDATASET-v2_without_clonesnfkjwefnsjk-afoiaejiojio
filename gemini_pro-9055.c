//GEMINI-pro DATASET v1.0 Category: Palindrome Checker ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 100

struct palindrome {
  char *str;
  int len;
};

struct palindrome *create_palindrome(char *str) {
  struct palindrome *p = malloc(sizeof(struct palindrome));
  if (!p) {
    return NULL;
  }
  p->str = strdup(str);
  if (!p->str) {
    free(p);
    return NULL;
  }
  p->len = strlen(str);
  return p;
}

void destroy_palindrome(struct palindrome *p) {
  free(p->str);
  free(p);
}

int is_palindrome(struct palindrome *p) {
  int i, j;
  for (i = 0, j = p->len - 1; i < j; i++, j--) {
    if (p->str[i] != p->str[j]) {
      return 0;
    }
  }
  return 1;
}

int main() {
  struct palindrome *p = create_palindrome("racecar");
  if (!p) {
    fprintf(stderr, "Error creating palindrome\n");
    return EXIT_FAILURE;
  }
  if (is_palindrome(p)) {
    printf("%s is a palindrome\n", p->str);
  } else {
    printf("%s is not a palindrome\n", p->str);
  }
  destroy_palindrome(p);
  return EXIT_SUCCESS;
}