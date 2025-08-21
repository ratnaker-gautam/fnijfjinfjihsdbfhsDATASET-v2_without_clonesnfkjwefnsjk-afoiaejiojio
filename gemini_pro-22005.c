//GEMINI-pro DATASET v1.0 Category: Hexadecimal Converter ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Mutex to protect shared data
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// Thread function to convert a hexadecimal string to an integer
void *hex_to_int(void *arg) {
  // Get the hexadecimal string from the argument
  char *hex_str = (char *)arg;

  // Convert the hexadecimal string to an integer
  int num = 0;
  for (int i = 0; hex_str[i] != '\0'; i++) {
    // Get the digit value of the current character
    int digit;
    if (hex_str[i] >= '0' && hex_str[i] <= '9') {
      digit = hex_str[i] - '0';
    } else if (hex_str[i] >= 'a' && hex_str[i] <= 'f') {
      digit = hex_str[i] - 'a' + 10;
    } else if (hex_str[i] >= 'A' && hex_str[i] <= 'F') {
      digit = hex_str[i] - 'A' + 10;
    } else {
      // Invalid character
      printf("Invalid hexadecimal string: %s\n", hex_str);
      return NULL;
    }

    // Multiply the current number by 16 and add the digit value
    num = num * 16 + digit;
  }

  // Lock the mutex to protect shared data
  pthread_mutex_lock(&mutex);

  // Print the converted integer
  printf("The integer value of %s is: %d\n", hex_str, num);

  // Unlock the mutex
  pthread_mutex_unlock(&mutex);

  return NULL;
}

int main() {
  // Create an array of hexadecimal strings
  char *hex_strs[] = {"1A", "45", "9F", "FF", "100", "ABC", "DEF"};

  // Create an array of threads
  pthread_t threads[7];

  // Create the threads
  for (int i = 0; i < 7; i++) {
    pthread_create(&threads[i], NULL, hex_to_int, (void *)hex_strs[i]);
  }

  // Join the threads
  for (int i = 0; i < 7; i++) {
    pthread_join(threads[i], NULL);
  }

  return 0;
}