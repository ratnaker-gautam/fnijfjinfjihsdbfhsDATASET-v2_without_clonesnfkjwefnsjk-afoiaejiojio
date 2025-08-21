//GEMINI-pro DATASET v1.0 Category: Digital Diary ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <inttypes.h>
#include <limits.h>
#include <float.h>
#include <complex.h>
#include <iso646.h>
#include <setjmp.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdbool.h>
#include <stddef.h>

#define N_DIARIES 3
#define MAX_DIARY_LENGTH 1000

typedef struct {
  char *name;
  char *contents;
  size_t length;
} diary_t;

diary_t diaries[N_DIARIES];

char *funny_names[] = {
  "The Diary of a Madman",
  "The Book of Secrets",
  "The Big Book of Lies"
};

void print_diary(diary_t *diary) {
  printf("Name: %s\n", diary->name);
  printf("Contents:\n");
  for (size_t i = 0; i < diary->length; i++) {
    printf("%c", diary->contents[i]);
  }
  printf("\n");
}

int main() {
  srand(time(NULL));

  for (int i = 0; i < N_DIARIES; i++) {
    diaries[i].name = funny_names[i];
    diaries[i].length = rand() % MAX_DIARY_LENGTH;
    diaries[i].contents = malloc(diaries[i].length + 1);
    for (size_t j = 0; j < diaries[i].length; j++) {
      diaries[i].contents[j] = 'a' + (rand() % 26);
    }
    diaries[i].contents[diaries[i].length] = '\0';
  }

  for (int i = 0; i < N_DIARIES; i++) {
    print_diary(&diaries[i]);
  }

  return 0;
}