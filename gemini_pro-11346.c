//GEMINI-pro DATASET v1.0 Category: Simple HTTP Proxy ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// Get ready to serve up some web magic!
int main() {
  // Step 1: Let's set up our proxy on a port like a boss!
  int proxy_port = 8080;
  int server_socket = socket(AF_INET, SOCK_STREAM, 0);
  if (server_socket == -1) {
    perror("Whoa, sorry, couldn't create the server socket!");
    return EXIT_FAILURE;
  }
  struct sockaddr_in server_addr;
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(proxy_port);
  server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
  if (bind(server_socket, (struct sockaddr *) &server_addr, sizeof(server_addr)) == -1) {
    perror("Bind failed, we're having a party here!");
    close(server_socket);
    return EXIT_FAILURE;
  }
  if (listen(server_socket, 10) == -1) {
    perror("Listen failed, let's try a different port!");
    close(server_socket);
    return EXIT_FAILURE;
  }
  printf("Yipee! Proxy listening on port %d, ready to connect you to the world!\n", proxy_port);

  // Step 2: Let's rock and roll with clients!
  while (1) {
    // Time for some client connection action!
    struct sockaddr_in client_addr;
    socklen_t client_addr_len = sizeof(client_addr);
    int client_socket = accept(server_socket, (struct sockaddr *) &client_addr, &client_addr_len);
    if (client_socket == -1) {
      perror("Accept failed, client connection lost!");
      continue;
    }
    printf("Hooray! Client connected from %s on port %d, let's make some magic happen!\n",
           inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

    // Step 3: Time to tunnel that HTTP request to the destination!
    char request[4096];
    int request_len = recv(client_socket, request, sizeof(request), 0);
    if (request_len == -1) {
      perror("Recv failed, no request from client!");
      close(client_socket);
      continue;
    }
    printf("Client request: %s", request);

    // Let's break down the request into its parts.
    char *method = strtok(request, " ");
    char *path = strtok(NULL, " ");
    char *protocol = strtok(NULL, "\r\n");

    // Step 4: Let's get the target server's address and port.
    char *host = strstr(request, "Host: ");
    if (!host) {
      perror("Host header not found in request!");
      close(client_socket);
      continue;
    }
    // Remove the "Host: " part from the header.
    host += strlen("Host: ");
    // Extract the host and port from the header.
    char *port_str;
    char *host_name = strtok_r(host, ":", &port_str);
    int port = atoi(port_str);
    if (!port) {
      port = 80; // Default to port 80 if not specified in the request.
    }
    printf("Forwarding request to %s:%d\n", host_name, port);

    // Step 5: Let's connect to the target server!
    int server_connect_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_connect_socket == -1) {
      perror("Couldn't connect to target server!");
      close(client_socket);
      continue;
    }
    struct sockaddr_in server_connect_addr;
    memset(&server_connect_addr, 0, sizeof(server_connect_addr));
    server_connect_addr.sin_family = AF_INET;
    server_connect_addr.sin_port = htons(port);
    if (inet_pton(AF_INET, host_name, &server_connect_addr.sin_addr) <= 0) {
      perror("Invalid target server address!");
      close(client_socket);
      continue;
    }
    if (connect(server_connect_socket, (struct sockaddr *) &server_connect_addr, sizeof(server_connect_addr)) == -1) {
      perror("Connection to target server failed!");
      close(client_socket);
      continue;
    }
    printf("Connected to target server %s:%d, let's relay the request!\n", host_name, port);

    // Step 6: Time to forward the request to the target server!
    if (send(server_connect_socket, request, request_len, 0) == -1) {
      perror("Send failed, couldn't forward request!");
      close(client_socket);
      continue;
    }
    printf("Request forwarded to target server, now let's get the response!\n");

    // Step 7: Let's grab the response from the target server!
    char response[4096];
    int response_len = recv(server_connect_socket, response, sizeof(response), 0);
    if (response_len == -1) {
      perror("Recv failed, no response from target server!");
      close(client_socket);
      continue;
    }
    printf("Response from target server: %s", response);

    // Step 8: Let's send the response back to our client!
    if (send(client_socket, response, response_len, 0) == -1) {
      perror("Send failed, couldn't send response to client!");
      close(client_socket);
      continue;
    }
    printf("Response sent back to client, mission accomplished!\n");

    // Step 9: Let's close up for this request!
    close(client_socket);
    close(server_connect_socket);
  }

  // Step 10: If we ever get here, it means something went wrong!
  close(server_socket);
  return EXIT_FAILURE;
}