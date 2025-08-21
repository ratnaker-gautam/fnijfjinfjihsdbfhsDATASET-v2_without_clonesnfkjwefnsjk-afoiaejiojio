//GEMINI-pro DATASET v1.0 Category: URL Sanitizer ; Style: mind-bending
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

// Hexadecimal digits
char hex_digits[] = {'0', '1', '2', '3', '4', '5', '6', '7', '8', '9',
                     'A', 'B', 'C', 'D', 'E', 'F'};

// URL-encode a given string
char *url_encode(char *str) {
  // Allocate memory for the encoded string
  char *encoded_str = malloc(strlen(str) * 3 + 1);
  if (!encoded_str) {
    return NULL;
  }

  // Initialize the encoded string
  encoded_str[0] = '\0';

  // Encode each character in the string
  for (int i = 0; str[i] != '\0'; i++) {
    // Check if the character is a reserved character
    if (strchr(":/#?&=+%[]", str[i])) {
      // Encode the character as a hexadecimal escape sequence
      sprintf(encoded_str, "%s%%%2X", encoded_str, str[i]);
    } else {
      // Append the character to the encoded string
      strcat(encoded_str, &str[i]);
    }
  }

  // Return the encoded string
  return encoded_str;
}

// URL-decode a given string
char *url_decode(char *str) {
  // Allocate memory for the decoded string
  char *decoded_str = malloc(strlen(str) + 1);
  if (!decoded_str) {
    return NULL;
  }

  // Initialize the decoded string
  decoded_str[0] = '\0';

  // Decode each character in the string
  for (int i = 0; str[i] != '\0'; i++) {
    // Check if the character is a hexadecimal escape sequence
    if (str[i] == '%') {
      // Decode the hexadecimal escape sequence
      char decoded_char = 0;
      for (int j = i + 1; j < i + 3; j++) {
        int digit_value = 0;
        if (str[j] >= '0' && str[j] <= '9') {
          digit_value = str[j] - '0';
        } else if (str[j] >= 'A' && str[j] <= 'F') {
          digit_value = str[j] - 'A' + 10;
        } else if (str[j] >= 'a' && str[j] <= 'f') {
          digit_value = str[j] - 'a' + 10;
        }
        decoded_char = (decoded_char << 4) | digit_value;
      }

      // Append the decoded character to the decoded string
      strcat(decoded_str, &decoded_char);

      // Advance the pointer to the next character
      i += 2;
    } else {
      // Append the character to the decoded string
      strcat(decoded_str, &str[i]);
    }
  }

  // Return the decoded string
  return decoded_str;
}

int main() {
  // URL to be sanitized
  char *url = "https://example.com/path/to/file.html?query=string&param=value";

  // URL-encode the URL
  char *encoded_url = url_encode(url);

  // Print the encoded URL
  printf("Encoded URL: %s\n", encoded_url);

  // URL-decode the encoded URL
  char *decoded_url = url_decode(encoded_url);

  // Print the decoded URL
  printf("Decoded URL: %s\n", decoded_url);

  // Free the allocated memory
  free(encoded_url);
  free(decoded_url);

  return 0;
}