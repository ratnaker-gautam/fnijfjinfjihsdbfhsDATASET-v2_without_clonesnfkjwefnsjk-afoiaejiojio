//GEMINI-pro DATASET v1.0 Category: TCP/IP Programming ; Style: futuristic
// **Cyberspace Explorators**

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

// **HoloNet Protocols**

#define PORT 5555
#define BUFFER_SIZE 1024

// **Quantum Transmission Function**

int transmit(int sockfd, char *message) {
  int len = strlen(message);
  int bytes_sent = send(sockfd, message, len, 0);
  if (bytes_sent == -1) {
    perror("Error sending message");
    return -1;
  }
  return bytes_sent;
}

// **Mainframe**

int main() {
  // **1. Engage Warp Drive**

  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    perror("Error creating socket");
    return -1;
  }

  // **2. Establish Astral Link**

  struct sockaddr_in server_addr;
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(PORT);
  server_addr.sin_addr.s_addr = INADDR_ANY;

  int bind_result = bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr));
  if (bind_result == -1) {
    perror("Error binding socket");
    return -1;
  }

  int listen_result = listen(sockfd, 5);
  if (listen_result == -1) {
    perror("Error listening for connections");
    return -1;
  }

  // **3. Welcome Aboard**

  printf("Waiting for astral travelers...\n");

  // **4. Hyperjump**

  int client_sockfd;
  struct sockaddr_in client_addr;
  socklen_t client_addr_len = sizeof(client_addr);

  while (1) {
    client_sockfd = accept(sockfd, (struct sockaddr *)&client_addr, &client_addr_len);
    if (client_sockfd == -1) {
      perror("Error accepting connection");
      continue;
    }

    // **5. Decode Transmission**

    char buffer[BUFFER_SIZE];
    int bytes_received = recv(client_sockfd, buffer, BUFFER_SIZE, 0);
    if (bytes_received == -1) {
      perror("Error receiving message");
      close(client_sockfd);
      continue;
    }

    // **6. Analyze Transmission**

    printf("Received message: %s\n", buffer);

    // **7. Prepare Response**

    char response[BUFFER_SIZE] = "Greetings, fellow traveler!\n";

    // **8. Transmit Response**

    int bytes_sent = transmit(client_sockfd, response);
    if (bytes_sent == -1) {
      close(client_sockfd);
      continue;
    }

    // **9. Disconnect**

    close(client_sockfd);
  }

  // **10. End Transmission**

  close(sockfd);

  return 0;
}