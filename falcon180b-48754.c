//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LEN 100
#define MAX_URLS 1000

typedef struct {
  char word[MAX_WORD_LEN];
  char url[MAX_URLS][256];
  int num_urls;
} word_url_pair;

void init_word_url_pair(word_url_pair *pair) {
  pair->num_urls = 0;
}

void add_url_to_pair(word_url_pair *pair, char *url) {
  if (pair->num_urls == MAX_URLS) {
    printf("Error: Too many URLs for this word.\n");
    return;
  }
  strcpy(pair->url[pair->num_urls], url);
  pair->num_urls++;
}

int main() {
  FILE *file;
  char word[MAX_WORD_LEN];
  char url[256];
  word_url_pair pair;

  init_word_url_pair(&pair);

  file = fopen("links.txt", "r");
  if (file == NULL) {
    printf("Error: Could not open file.\n");
    return 1;
  }

  while (fscanf(file, "%s %s", word, url) == 2) {
    printf("Word: %s\n", word);
    printf("URL: %s\n", url);
    add_url_to_pair(&pair, url);
  }

  fclose(file);

  printf("Total URLs: %d\n", pair.num_urls);

  return 0;
}