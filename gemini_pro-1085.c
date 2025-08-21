//GEMINI-pro DATASET v1.0 Category: String manipulation ; Style: Ada Lovelace
#include "stdio.h"
#include "stdlib.h"

// Calculate the length of a string
int strlen(char* str) {
  int len = 0;
  while (*str != '\0') {
    len++;
    str++;
  }
  return len;
}

// Copy a string into another string
char* strcpy(char* dest, char* src) {
  int i = 0;
  while (src[i] != '\0') {
    dest[i] = src[i];
    i++;
  }
  dest[i] = '\0';

  return dest;
}

// Concatenate two strings into a new string
char* strcat(char* dest, char* src) {
  int dest_len = strlen(dest);
  int src_len = strlen(src);
  char* new_str = malloc(dest_len + src_len + 1);
  strcpy(new_str, dest);
  strcpy(new_str + dest_len, src);

  return new_str;
}

// Compare two strings
int strcmp(char* str1, char* str2) {
  int i = 0;
  while (str1[i] != '\0' && str2[i] != '\0') {
    if (str1[i] != str2[i]) {
      return str1[i] - str2[i];
    }
    i++;
  }

  if (str1[i] == '\0' && str2[i] == '\0') {
    return 0;
  } else if (str1[i] == '\0') {
    return -1;
  } else {
    return 1;
  }
}

// Reverse a string
char* strrev(char* str) {
  int len = strlen(str);
  char* new_str = malloc(len + 1);
  int i = 0;
  int j = len - 1;
  while (i < len) {
    new_str[i] = str[j];
    i++;
    j--;
  }
  new_str[len] = '\0';

  return new_str;
}

// Convert a string to lowercase
char* strlwr(char* str) {
  int len = strlen(str);
  char* new_str = malloc(len + 1);
  int i = 0;
  while (str[i] != '\0') {
    new_str[i] = tolower(str[i]);
    i++;
  }
  new_str[len] = '\0';

  return new_str;
}

// Convert a string to upper case
char* strupr(char* str) {
  int len = strlen(str);
  char* new_str = malloc(len + 1);
  int i = 0;
  while (str[i] != '\0') {
    new_str[i] = toupper(str[i]);
    i++;
  }
  new_str[len] = '\0';

  return new_str;
}

// Insert a character into a string at a given index
char* strinsert(char* str, char ch, int index) {
  int len = strlen(str);
  char* new_str = malloc(len + 2);
  int i = 0;
  while (i < index) {
    new_str[i] = str[i];
    i++;
  }
  new_str[i] = ch;
  i++;
  while (i < len + 1) {
    new_str[i] = str[i - 1];
    i++;
  }
  new_str[len + 1] = '\0';

  return new_str;
}

// Delete a character from a string at a given index
char* strdelete(char* str, int index) {
  int len = strlen(str);
  char* new_str = malloc(len);
  int i = 0;
  int j = 0;
  while (i < len) {
    if (i == index) {
      i++;
      continue;
    }
    new_str[j] = str[i];
    i++;
    j++;
  }
  new_str[len - 1] = '\0';

  return new_str;
}

// Find the index of the first occurrence of a character in a string
int strchr(char* str, char ch) {
  int len = strlen(str);
  int i = 0;
  while (i < len) {
    if (str[i] == ch) {
      return i;
    }
    i++;
  }

  return -1;
}

// Find the index of the last occurrence of a character in a string
int strrchr(char* str, char ch) {
  int len = strlen(str);
  int i = len - 1;
  while (i >= 0) {
    if (str[i] == ch) {
      return i;
    }
    i--;
  }

  return -1;
}

// Split a string into an array of strings using a delimiter
char** strsplit(char* str, char delimiter) {
  int len = strlen(str);
  int num_tokens = 0;
  for (int i = 0; i < len; i++) {
    if (str[i] == delimiter) {
      num_tokens++;
    }
  }

  char** tokens = malloc((num_tokens + 1) * sizeof(char*));
  int token_index = 0;
  char* token = strtok(str, delimiter);
  while (token != NULL) {
    tokens[token_index] = token;
    token_index++;
    token = strtok(NULL, delimiter);
  }
  tokens[num_tokens] = NULL;

  return tokens;
}

// Join an array of strings into a single string using a delimiter
char* strjoin(char** str, int num_str, char delim) {
  int total_len = 0;
  for (int i = 0; i < num_str; i++) {
    total_len += strlen(str[i]);
  }
  total_len += num_str - 1;

  char* new_str = malloc(total_len + 1);
  int i = 0;
  int j = 0;
  while (i < num_str) {
    int str_len = strlen(str[i]);
    for (int k = 0; k < str_len; k++) {
      new_str[j] = str[i][k];
      j++;
    }

    if (i < num_str - 1) {
      new_str[j] = delim;
      j++;
    }

    i++;
  }
  new_str[total_len] = '\0';

  return new_str;
}

int main() {
  printf("Hello, world!\n");
  return 0;
}