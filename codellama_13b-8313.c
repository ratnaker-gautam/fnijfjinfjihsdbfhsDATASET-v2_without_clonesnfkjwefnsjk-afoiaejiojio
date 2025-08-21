//Code Llama-13B DATASET v1.0 Category: TCP/IP Programming ; Style: lively
#include <stdio.h>
  #include <stdlib.h>
  #include <string.h>
  #include <sys/socket.h>
  #include <arpa/inet.h>
  #include <unistd.h>

  #define PORT 8080
  #define BUF_SIZE 1024

  int main() {
      int sock, client_sock;
      struct sockaddr_in server_addr, client_addr;
      socklen_t client_len = sizeof(client_addr);
      char buffer[BUF_SIZE];

      // Create the socket
      sock = socket(AF_INET, SOCK_STREAM, 0);
      if (sock < 0) {
          perror("Socket creation failed");
          exit(EXIT_FAILURE);
      }

      // Set up the server address
      server_addr.sin_family = AF_INET;
      server_addr.sin_addr.s_addr = INADDR_ANY;
      server_addr.sin_port = htons(PORT);

      // Bind the socket to the address
      if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
          perror("Bind failed");
          exit(EXIT_FAILURE);
      }

      // Listen for incoming connections
      if (listen(sock, 3) < 0) {
          perror("Listen failed");
          exit(EXIT_FAILURE);
      }

      printf("Server listening on port %d\n", PORT);

      while (1) {
          // Accept incoming connection
          client_sock = accept(sock, (struct sockaddr *)&client_addr, &client_len);
          if (client_sock < 0) {
              perror("Accept failed");
              exit(EXIT_FAILURE);
          }

          printf("Client connected with address %s, port %d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

          // Receive the message
          while (1) {
              int bytes_received = recv(client_sock, buffer, BUF_SIZE, 0);
              if (bytes_received < 0) {
                  perror("Receive failed");
                  exit(EXIT_FAILURE);
              }

              if (bytes_received == 0) {
                  break;
              }

              printf("Received message: %s\n", buffer);
          }

          // Send the message back
          char* msg = "Hello, client!";
          send(client_sock, msg, strlen(msg), 0);

          // Close the connection
          close(client_sock);
      }

      // Close the socket
      close(sock);
      return 0;
  }