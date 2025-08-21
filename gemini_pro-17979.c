//GEMINI-pro DATASET v1.0 Category: Sentiment analysis tool ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <math.h>

#define MAX_WORDS  1000
#define MAX_LENGTH 100

typedef struct {
  char word[MAX_LENGTH];
  int  count;
  float sentiment;
} Word;

Word  words[MAX_WORDS];
int  num_words = 0;

int  readline(FILE *fp, char *line, int size) {
  int  c = 0;
  int  i = 0;
  while(i < size-1 && (c = fgetc(fp)) != EOF && c != '\n') {
    line[i++] = (char) c;
  }
  line[i] = '\0';
  return i;
}

int  tokenize(char *line, char **tokens) {
  char *p = line;
  int   i = 0;
  while(*p != '\0') {
    while(isspace(*p)) {
      ++p;
    }
    if(*p != '\0') {
      tokens[i++] = p;
      while(*p != '\0' && !isspace(*p)) {
        ++p;
      }
      if(*p != '\0') {
        *p++ = '\0';
      }
    }
  }
  return i;
}

int  load_words(const char *filename) {
  FILE    *fp  = fopen(filename, "r");
  char     line[MAX_LENGTH];
  char    *tokens[MAX_LENGTH];
  float    sentiment;
  if(fp == NULL) {
    fprintf(stderr, "Error: Unable to open file %s\n", filename);
    return -1;
  }
  while(readline(fp, line, MAX_LENGTH) > 0) {
    int  num_tokens = tokenize(line, tokens);
    if(num_tokens >= 3) {
      sentiment = atof(tokens[2]);
      if(sentiment >= -1.0 && sentiment <= 1.0) {
        strcpy(words[num_words].word, tokens[0]);
        words[num_words].count = atoi(tokens[1]);
        words[num_words].sentiment = sentiment;
        ++num_words;
      }
    }
  }
  fclose(fp);
  return num_words;
}

int  main(int argc, char **argv) {
  if(argc < 2) {
    fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
    return -1;
  }
  if(load_words(argv[1]) < 0) {
    fprintf(stderr, "Error: Unable to load words from file %s\n", argv[1]);
    return -1;
  }
  char     line[MAX_LENGTH];
  char    *tokens[MAX_LENGTH];
  float    sentiment = 0.0;
  int     num_tokens;
  while(readline(stdin, line, MAX_LENGTH) > 0) {
    num_tokens = tokenize(line, tokens);
    sentiment = 0.0;
    for(int i = 0; i < num_tokens; ++i) {
      for(int j = 0; j < num_words; ++j) {
        if(strcmp(tokens[i], words[j].word) == 0) {
          sentiment += words[j].sentiment;
        }
      }
    }
    if(sentiment < -0.5) {
      printf("Negative\n");
    }
    else if(sentiment >= -0.5 && sentiment <= 0.5) {
      printf("Neutral\n");
    }
    else {
      printf("Positive\n");
    }
  }
  return 0;
}