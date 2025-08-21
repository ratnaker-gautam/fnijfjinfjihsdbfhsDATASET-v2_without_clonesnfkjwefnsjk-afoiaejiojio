//Gemma-7B DATASET v1.0 Category: Metadata Extractor ; Style: active
#include <stdio.h>
#include <string.h>
#include <ctype.h>

int main() {
  char str[] = "This string has C metadata, such as: "
    "Author: John Doe\n"
    "Version: 1.2.3\n"
    "License: GPLv2\n";

  // Extract metadata using regular expressions
  char *author = NULL, *version = NULL, *license = NULL;
  author = strstr(str, "Author:");
  version = strstr(str, "Version:");
  license = strstr(str, "License:");

  // Remove metadata delimiters and normalize whitespace
  if (author) {
    author = strchr(author, ':') + 1;
    while (isspace(*author)) {
      *author++ = '\0';
    }
  }

  if (version) {
    version = strchr(version, ':') + 1;
    while (isspace(*version)) {
      *version++ = '\0';
    }
  }

  if (license) {
    license = strchr(license, ':') + 1;
    while (isspace(*license)) {
      *license++ = '\0';
    }
  }

  // Print extracted metadata
  if (author) {
    printf("Author: %s\n", author);
  }

  if (version) {
    printf("Version: %s\n", version);
  }

  if (license) {
    printf("License: %s\n", license);
  }

  return 0;
}