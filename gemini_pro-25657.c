//GEMINI-pro DATASET v1.0 Category: Simple HTTP Proxy ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <pthread.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

// Define the maximum buffer size for receiving and sending data.
#define MAX_BUF_SIZE 1024

// Define the maximum number of client connections.
#define MAX_CONNECTIONS 10

// Define the port number for the proxy server.
#define PORT 8080

// Define the maximum number of times to retry connecting to a server.
#define MAX_RETRIES 5

// Define the maximum amount of time to wait for a response from a server.
#define MAX_TIMEOUT 10

// Create a shared memory structure to store the client connections.
typedef struct {
  int fd;                 // The file descriptor for the client connection.
  struct sockaddr_in addr; // The address of the client.
} client_conn;

client_conn clients[MAX_CONNECTIONS];

// Create a mutex to protect the shared memory structure.
pthread_mutex_t clients_mutex = PTHREAD_MUTEX_INITIALIZER;

// Function to handle client connections.
void *handle_client(void *arg) {
  int fd = *(int *)arg;
  char buf[MAX_BUF_SIZE];
  int n;

  // Read the request from the client.
  n = read(fd, buf, MAX_BUF_SIZE);
  if (n <= 0) {
    // If there was an error reading from the client, close the connection.
    close(fd);
    return NULL;
  }

  // Parse the request.
  char *method = strtok(buf, " ");
  char *path = strtok(NULL, " ");
  char *version = strtok(NULL, "\r\n");

  // Check if the request is valid.
  if (strcmp(method, "GET") != 0 || strcmp(version, "HTTP/1.1") != 0) {
    // If the request is not valid, send a 400 Bad Request response.
    char response[] = "HTTP/1.1 400 Bad Request\r\nContent-Length: 0\r\n\r\n";
    write(fd, response, strlen(response));

    // Close the connection.
    close(fd);
    return NULL;
  }

  // Send a request to the server.
  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    // If there was an error creating the socket, close the connection.
    close(fd);
    return NULL;
  }

  struct sockaddr_in server_addr;
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(80);
  server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

  int retries = 0;
  while (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1 && retries++ < MAX_RETRIES) {
    // If there was an error connecting to the server, retry.
  }

  if (retries >= MAX_RETRIES) {
    // If the maximum number of retries has been exceeded, close the connection.
    close(fd);
    close(sockfd);
    return NULL;
  }

  // Write the request to the server.
  write(sockfd, buf, n);

  // Read the response from the server.
  n = read(sockfd, buf, MAX_BUF_SIZE);
  if (n <= 0) {
    // If there was an error reading from the server, close the connection.
    close(fd);
    close(sockfd);
    return NULL;
  }

  // Send the response to the client.
  write(fd, buf, n);

  // Close the connections.
  close(fd);
  close(sockfd);

  return NULL;
}

// Function to accept client connections.
void accept_clients(int listenfd) {
  while (1) {
    // Accept a new client connection.
    int fd = accept(listenfd, NULL, NULL);
    if (fd == -1) {
      // If there was an error accepting the connection, continue.
      continue;
    }

    // Add the client connection to the shared memory structure.
    pthread_mutex_lock(&clients_mutex);
    for (int i = 0; i < MAX_CONNECTIONS; i++) {
      if (clients[i].fd == -1) {
        clients[i].fd = fd;
        pthread_mutex_unlock(&clients_mutex);

        // Create a new thread to handle the client connection.
        pthread_t thread;
        pthread_create(&thread, NULL, handle_client, &fd);

        break;
      }
    }
    pthread_mutex_unlock(&clients_mutex);
  }
}

int main(int argc, char **argv) {
  // Create a socket for listening for client connections.
  int listenfd = socket(AF_INET, SOCK_STREAM, 0);
  if (listenfd == -1) {
    // If there was an error creating the socket, exit the program.
    perror("socket");
    exit(1);
  }

  // Set the socket to be non-blocking.
  int flags = fcntl(listenfd, F_GETFL, 0);
  fcntl(listenfd, F_SETFL, flags | O_NONBLOCK);

  // Bind the socket to the specified port.
  struct sockaddr_in addr;
  addr.sin_family = AF_INET;
  addr.sin_port = htons(PORT);
  addr.sin_addr.s_addr = INADDR_ANY;
  if (bind(listenfd, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
    // If there was an error binding the socket, exit the program.
    perror("bind");
    exit(1);
  }

  // Start listening for client connections.
  if (listen(listenfd, SOMAXCONN) == -1) {
    // If there was an error listening for client connections, exit the program.
    perror("listen");
    exit(1);
  }

  // Accept client connections.
  accept_clients(listenfd);

  // Close the socket.
  close(listenfd);

  return 0;
}