//LLAMA2-13B DATASET v1.0 Category: Chat server ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main(int argc, char *argv[]) {
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  struct sockaddr_in server_addr = {
    .sin_family = AF_INET,
    .sin_port = htons(PORT),
    .sin_addr.s_addr = INADDR_ANY
  };

  if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("bind failed");
    exit(1);
  }

  if (listen(sock, 3) < 0) {
    perror("listen failed");
    exit(1);
  }

  printf("Chat server listening on port %d...\n", PORT);

  while (1) {
    int client_sock = accept(sock, NULL, NULL);
    char buff[256];

    printf("New client connected...\n");

    while (1) {
      int len = recv(client_sock, buff, 256, 0);
      if (len <= 0) break;

      // Statistical analysis of the chat messages
      unsigned long long int total_messages = 0;
      unsigned long long int total_words = 0;
      unsigned long long int total_characters = 0;
      unsigned long long int average_words_per_message = 0;
      unsigned long long int average_characters_per_message = 0;

      for (char *ptr = buff; *ptr != '\0'; ptr++) {
        if (*ptr == ' ' || *ptr == '\n') {
          total_words++;
          average_words_per_message += total_words;
        }
        total_characters += strcspn(ptr, " \n");
        average_characters_per_message += total_characters;
      }

      printf("Client %d: Sent message with %llu words and %llu characters (avg. %llu words/msg, %llu char/msg)\n",
             client_sock, total_words, total_characters, average_words_per_message, average_characters_per_message);

      send(client_sock, "Hello, client! How are you today?", 256, 0);
    }

    close(client_sock);
  }

  close(sock);

  return 0;
}