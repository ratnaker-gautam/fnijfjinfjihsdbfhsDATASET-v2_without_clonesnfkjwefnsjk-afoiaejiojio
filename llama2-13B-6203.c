//LLAMA2-13B DATASET v1.0 Category: Text processing ; Style: distributed
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main(int argc, char *argv[]) {
  int sock, cli_sock;
  struct sockaddr_in serv_addr, cli_addr;
  socklen_t len = sizeof(cli_addr);
  char buffer[256];
  char word_buffer[256];
  int i, j;

  // Create a socket
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket creation failed");
    exit(1);
  }

  // Set up server address
  memset(&serv_addr, 0, sizeof(serv_addr));
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_port = htons(PORT);
  inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr);

  // Bind the socket to the address and port
  if (bind(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
    perror("binding failed");
    exit(1);
  }

  // Listen for incoming connections
  if (listen(sock, 3) < 0) {
    perror("listening failed");
    exit(1);
  }

  printf("Listening for incoming connections...\n");

  // Accept an incoming connection
  cli_sock = accept(sock, (struct sockaddr *)&cli_addr, &len);
  if (cli_sock < 0) {
    perror("accept failed");
    exit(1);
  }

  printf("Connection accepted from %s:%d\n",
         inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

  // Read the sentence from the client
  read(cli_sock, buffer, sizeof(buffer));
  buffer[sizeof(buffer) - 1] = '\0';
  printf("Received sentence: %s\n", buffer);

  // Process the sentence and send the first letter of each word to the client
  for (i = 0; i < strlen(buffer); i++) {
    char word = buffer[i];
    if (word == ' ' || word == '\n') continue;
    word_buffer[0] = word;
    word_buffer[1] = '\0';
    send(cli_sock, word_buffer, strlen(word_buffer), 0);
  }

  close(cli_sock);
  return 0;
}