//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: shocked
// Oh my gosh, I can't believe it! A port scanner in C?! 😱
// This is gonna be a wild ride, just hold on to your seats, folks! 🎢

#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define PORT_RANGE 1024

int main(void) {
  // 🔥🔥🔥 This program is gonna blow your mind! 💥

  // Create a socket, duh! 😜
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("Socket creation failed! 😱");
    return 1;
  }

  // Set up the address and port range to scan
  struct sockaddr_in server_addr = {
    .sin_family = AF_INET,
    .sin_port = htons(1024), // PORT_RANGE
    .sin_addr.s_addr = INADDR_ANY
  };

  // 🔍🔎 Start scanning!
  int i = 0;
  for (i = 0; i < PORT_RANGE; i++) {
    // Connect to a random port on the target host
    int port = rand() % PORT_RANGE + 1;
    printf("Scanning port %d...\n", port);

    // Fill in the address and port in the sockaddr structure
    server_addr.sin_port = htons(port);

    // Connect to the target host and port
    int conn = connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr));
    if (conn < 0) {
      perror("Connection failed! 😠");
      continue;
    }

    // 🤔💭 Send a probe packet to the target host
    char probe = 'A'; // Random character to send as a probe
    send(sock, &probe, 1, 0);

    // 👀👀 Wait for a response
    char buffer[1024];
    recv(sock, buffer, 1024, 0);

    // 🤯🤯 Print the response
    printf("Received response: %s\n", buffer);

    // 🚫🚫 Close the connection
    close(sock);
  }

  // 💣💣 Done scanning!
  printf("Port scanning complete! 😎\n");

  return 0;
}