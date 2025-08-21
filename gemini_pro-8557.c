//GEMINI-pro DATASET v1.0 Category: Spam Detection System ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  char *words;
  size_t capacity;
  size_t length;
} SpamDictionary;

SpamDictionary *spam_dictionary_new() {
  SpamDictionary *dict = malloc(sizeof(SpamDictionary));
  if (dict == NULL) {
    return NULL;
  }

  dict->capacity = 10;
  dict->length = 0;
  dict->words = malloc(sizeof(char *) * dict->capacity);
  if (dict->words == NULL) {
    free(dict);
    return NULL;
  }

  return dict;
}

void spam_dictionary_free(SpamDictionary *dict) {
  for (size_t i = 0; i < dict->length; i++) {
    free(dict->words[i]);
  }
  free(dict->words);
  free(dict);
}

int spam_dictionary_add(SpamDictionary *dict, const char *word) {
  if (dict->length == dict->capacity) {
    size_t new_capacity = dict->capacity * 2;
    char **new_words = malloc(sizeof(char *) * new_capacity);
    if (new_words == NULL) {
      return -1;
    }

    for (size_t i = 0; i < dict->length; i++) {
      new_words[i] = dict->words[i];
    }
    free(dict->words);
    dict->words = new_words;
    dict->capacity = new_capacity;
  }

  dict->words[dict->length++] = strdup(word);
  return 0;
}

int spam_dictionary_load(SpamDictionary *dict, const char *filename) {
  FILE *f = fopen(filename, "r");
  if (f == NULL) {
    return -1;
  }

  char buf[1024];
  while (fgets(buf, sizeof(buf), f) != NULL) {
    char *word = strtok(buf, "\n");
    if (word != NULL) {
      spam_dictionary_add(dict, word);
    }
  }

  fclose(f);
  return 0;
}

int spam_dictionary_is_spam(SpamDictionary *dict, const char *text) {
  char *word = strtok((char *)text, " ");
  while (word != NULL) {
    for (size_t i = 0; i < dict->length; i++) {
      if (strcmp(word, dict->words[i]) == 0) {
        return 1;
      }
    }
    word = strtok(NULL, " ");
  }

  return 0;
}

int main(int argc, char **argv) {
  if (argc != 2) {
    fprintf(stderr, "Usage: %s <spam_dictionary_file>\n", argv[0]);
    return EXIT_FAILURE;
  }

  SpamDictionary *dict = spam_dictionary_new();
  if (dict == NULL) {
    fprintf(stderr, "Failed to create spam dictionary\n");
    return EXIT_FAILURE;
  }

  if (spam_dictionary_load(dict, argv[1]) != 0) {
    fprintf(stderr, "Failed to load spam dictionary\n");
    spam_dictionary_free(dict);
    return EXIT_FAILURE;
  }

  char buf[1024];
  while (fgets(buf, sizeof(buf), stdin) != NULL) {
    if (spam_dictionary_is_spam(dict, buf)) {
      printf("SPAM: %s\n", buf);
    }
  }

  spam_dictionary_free(dict);
  return EXIT_SUCCESS;
}