//LLAMA2-13B DATASET v1.0 Category: Matrix operations ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8888

int main(int argc, char *argv[]) {
  int sock, conn_sock;
  struct sockaddr_in server, client;
  char buffer[256];
  int bytes_sent, bytes_recv;

  // Create a socket
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("Socket creation failed");
    exit(1);
  }

  // Set up server address
  memset(&server, 0, sizeof(server));
  server.sin_family = AF_INET;
  server.sin_addr.s_addr = inet_addr("127.0.0.1"); // Replace with actual IP address
  server.sin_port = htons(PORT);

  // Bind the socket to the address and port
  if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
    perror("Binding failed");
    exit(1);
  }

  // Listen for incoming connections
  if (listen(sock, 3) < 0) {
    perror("Listening failed");
    exit(1);
  }

  printf("Server listening on port %d...\n", PORT);

  // Accept an incoming connection
  conn_sock = accept(sock, (struct sockaddr *)&client, &bytes_recv);
  if (conn_sock < 0) {
    perror("Accept failed");
    exit(1);
  }

  printf("Connection established with client...\n");

  // Perform matrix operations
  int rows1, cols1, rows2, cols2;
  double *mat1, *mat2, *res;

  // Get matrix dimensions from client
  read(conn_sock, buffer, 256);
  sscanf(buffer, "%d %d %d %d", &rows1, &cols1, &rows2, &cols2);

  // Allocate memory for matrices
  mat1 = (double *)malloc(rows1 * cols1 * sizeof(double));
  mat2 = (double *)malloc(rows2 * cols2 * sizeof(double));
  res = (double *)malloc(rows1 * cols2 * sizeof(double));

  // Copy matrices from client
  read(conn_sock, mat1, rows1 * cols1 * sizeof(double));
  read(conn_sock, mat2, rows2 * cols2 * sizeof(double));

  // Perform matrix operations
  for (int i = 0; i < rows1; i++) {
    for (int j = 0; j < cols2; j++) {
      res[i * cols2 + j] = mat1[i * cols1 + j] + mat2[i * cols2 + j];
    }
  }

  // Send result to client
  write(conn_sock, res, rows1 * cols2 * sizeof(double));

  // Free memory
  free(mat1);
  free(mat2);
  free(res);

  close(conn_sock);
  close(sock);

  return 0;
}