//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("Socket creation failed");
    exit(EXIT_FAILURE);
  }

  struct sockaddr_in server_addr = {
    .sin_family = AF_INET,
    .sin_addr.s_addr = INADDR_ANY,
    .sin_port = htons(8080)
  };

  if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("Binding failed");
    exit(EXIT_FAILURE);
  }

  listen(sock, MAX_CLIENTS);

  printf("Server listening on port %d...\n", server_addr.sin_port);

  while (1) {
    int client_sock = accept(sock, NULL, NULL);
    if (client_sock < 0) {
      perror("Accept failed");
      continue;
    }

    char buffer[BUFFER_SIZE];
    int bytes_read = read(client_sock, buffer, BUFFER_SIZE);
    if (bytes_read < 0) {
      perror("Read failed");
      close(client_sock);
      continue;
    }

    printf("Received message: %s\n", buffer);

    // Statistical analysis of the message
    int num_words = 0;
    int word_frequency[10];
    for (int i = 0; i < bytes_read; i++) {
      if (isalpha(buffer[i])) {
        char word[10];
        int j = 0;
        while (isalpha(buffer[i + j]) && j < 9) {
          word[j] = buffer[i + j];
          j++;
        }
        word[j] = '\0';
        if (strcmp(word, "") != 0) {
          word_frequency[num_words] = 1;
          num_words++;
        }
      }
    }

    // Print the word frequency distribution
    for (int i = 0; i < num_words; i++) {
      printf("%d. %s\n", i + 1, word_frequency[i] == 1 ? "None" : word_frequency[i] == 2 ? "Two" : word_frequency[i] == 3 ? "Three" : word_frequency[i] == 4 ? "Four" : word_frequency[i] == 5 ? "Five" : word_frequency[i] == 6 ? "Six" : word_frequency[i] == 7 ? "Seven" : word_frequency[i] == 8 ? "Eight" : word_frequency[i] == 9 ? "Nine" : word_frequency[i] == 10 ? "Ten" : "More than ten");
    }

    close(client_sock);
  }

  close(sock);

  return 0;
}