//Gemma-7B DATASET v1.0 Category: File Backup System ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <unistd.h>

#define MAX_FILE_SIZE 1024

int main() {
  int sockfd, portno, n, client_fd;
  char filename[256], data[MAX_FILE_SIZE], buffer[MAX_FILE_SIZE];
  struct sockaddr_in server_addr, client_addr;
  FILE *fp;

  // Define the server port
  portno = 8080;

  // Create a socket
  sockfd = socket(AF_INET, SOCK_STREAM, htons(portno));

  // Bind the socket to the port
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(portno);
  bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr));

  // Listen for clients
  while (1) {
    // Accept a client connection
    client_fd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);

    // Receive the filename
    n = recv(client_fd, filename, 256, 0);

    // Create a file pointer
    fp = fopen(filename, "w");

    // Receive the file data
    while (n > 0) {
      n = recv(client_fd, buffer, MAX_FILE_SIZE, 0);
      fwrite(buffer, 1, n, fp);
    }

    // Close the file pointer
    fclose(fp);

    // Close the client connection
    close(client_fd);
  }

  return 0;
}