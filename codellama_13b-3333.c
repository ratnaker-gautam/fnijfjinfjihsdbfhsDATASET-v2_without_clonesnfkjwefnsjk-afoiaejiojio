//Code Llama-13B DATASET v1.0 Category: Socket programming ; Style: detailed
#include <stdio.h>
  #include <stdlib.h>
  #include <string.h>
  #include <unistd.h>
  #include <sys/types.h>
  #include <sys/socket.h>
  #include <netinet/in.h>
  #include <arpa/inet.h>

  int main(int argc, char *argv[]) {
      int sock, client_sock, bytes_read;
      char send_data[1024], recv_data[1024];
      struct sockaddr_in server, client;
      socklen_t addr_len = sizeof(struct sockaddr_in);

      // Create a socket
      sock = socket(AF_INET, SOCK_STREAM, 0);
      if (sock == -1) {
          perror("Socket creation failed");
          exit(EXIT_FAILURE);
      }

      // Set server address
      server.sin_family = AF_INET;
      server.sin_port = htons(9090);
      server.sin_addr.s_addr = INADDR_ANY;

      // Bind the socket to the server address
      if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
          perror("Bind failed");
          exit(EXIT_FAILURE);
      }

      // Listen for incoming connections
      if (listen(sock, 3) < 0) {
          perror("Listen failed");
          exit(EXIT_FAILURE);
      }

      // Accept incoming connections
      client_sock = accept(sock, (struct sockaddr *)&client, &addr_len);
      if (client_sock < 0) {
          perror("Accept failed");
          exit(EXIT_FAILURE);
      }

      // Receive data from the client
      bytes_read = recv(client_sock, recv_data, 1024, 0);
      if (bytes_read < 0) {
          perror("Recv failed");
          exit(EXIT_FAILURE);
      }
      printf("Received %d bytes from client: %s\n", bytes_read, recv_data);

      // Send data to the client
      memset(send_data, 0, sizeof(send_data));
      sprintf(send_data, "Hello, client! You sent me %d bytes.", bytes_read);
      bytes_read = send(client_sock, send_data, strlen(send_data), 0);
      if (bytes_read < 0) {
          perror("Send failed");
          exit(EXIT_FAILURE);
      }
      printf("Sent %d bytes to client\n", bytes_read);

      // Close the socket
      close(sock);

      return 0;
  }