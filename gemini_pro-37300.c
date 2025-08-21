//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <openssl/ssl.h>
#include <openssl/err.h>

#define PORT 443
#define MAX_CLIENTS 128
#define MAX_REQUEST_SIZE 1024

// These are global variables because they need to be accessed by multiple functions.
SSL_CTX *ssl_ctx;
int server_fd;

// This function initializes the OpenSSL library and creates a new SSL context.
void init_openssl() {
  SSL_library_init();
  OpenSSL_add_all_algorithms();
  SSL_load_error_strings();
  ssl_ctx = SSL_CTX_new(TLS_server_method());
  if (ssl_ctx == NULL) {
    fprintf(stderr, "Error creating SSL context: %s\n", ERR_error_string(ERR_get_error(), NULL));
    exit(1);
  }
}

// This function loads the server's certificate and private key into the SSL context.
void load_certificates() {
  if (SSL_CTX_use_certificate_file(ssl_ctx, "server.crt", SSL_FILETYPE_PEM) != 1) {
    fprintf(stderr, "Error loading server certificate: %s\n", ERR_error_string(ERR_get_error(), NULL));
    exit(1);
  }
  if (SSL_CTX_use_PrivateKey_file(ssl_ctx, "server.key", SSL_FILETYPE_PEM) != 1) {
    fprintf(stderr, "Error loading server private key: %s\n", ERR_error_string(ERR_get_error(), NULL));
    exit(1);
  }
}

// This function creates a new socket and binds it to the specified port.
void create_server_socket() {
  struct sockaddr_in addr;

  server_fd = socket(AF_INET, SOCK_STREAM, 0);
  if (server_fd < 0) {
    perror("Error creating server socket");
    exit(1);
  }

  memset(&addr, 0, sizeof(addr));
  addr.sin_family = AF_INET;
  addr.sin_addr.s_addr = INADDR_ANY;
  addr.sin_port = htons(PORT);

  if (bind(server_fd, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
    perror("Error binding server socket to port");
    exit(1);
  }
}

// This function listens for incoming connections on the server socket.
void listen_for_connections() {
  if (listen(server_fd, MAX_CLIENTS) < 0) {
    perror("Error listening for connections on server socket");
    exit(1);
  }
}

// This function accepts an incoming connection and returns a new socket for communicating with the client.
int accept_connection() {
  struct sockaddr_in client_addr;
  socklen_t client_addr_len = sizeof(client_addr);

  int client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &client_addr_len);
  if (client_fd < 0) {
    perror("Error accepting connection");
    return -1;
  }

  return client_fd;
}

// This function handles a request from a client.
void handle_request(int client_fd) {
  SSL *ssl = SSL_new(ssl_ctx);
  if (ssl == NULL) {
    fprintf(stderr, "Error creating SSL object: %s\n", ERR_error_string(ERR_get_error(), NULL));
    close(client_fd);
    return;
  }

  if (SSL_set_fd(ssl, client_fd) != 1) {
    fprintf(stderr, "Error setting SSL file descriptor: %s\n", ERR_error_string(ERR_get_error(), NULL));
    SSL_free(ssl);
    close(client_fd);
    return;
  }

  if (SSL_accept(ssl) != 1) {
    fprintf(stderr, "Error accepting SSL connection: %s\n", ERR_error_string(ERR_get_error(), NULL));
    SSL_free(ssl);
    close(client_fd);
    return;
  }

  char request[MAX_REQUEST_SIZE];
  int request_len = SSL_read(ssl, request, MAX_REQUEST_SIZE);
  if (request_len < 0) {
    fprintf(stderr, "Error reading request: %s\n", ERR_error_string(ERR_get_error(), NULL));
    SSL_free(ssl);
    close(client_fd);
    return;
  }

  // Parse the request and generate a response.
  char response[] = "HTTP/1.1 200 OK\r\nContent-Type: text/plain\r\n\r\nHello, world!";

  // Send the response to the client.
  SSL_write(ssl, response, strlen(response));

  // Clean up.
  SSL_free(ssl);
  close(client_fd);
}

// This function starts the web server.
void start_server() {
  create_server_socket();
  listen_for_connections();

  while (1) {
    int client_fd = accept_connection();
    if (client_fd < 0) {
      continue;
    }

    handle_request(client_fd);
  }
}

// This function cleans up the resources used by the web server.
void cleanup() {
  SSL_CTX_free(ssl_ctx);
  close(server_fd);
}

int main() {
  init_openssl();
  load_certificates();
  start_server();
  cleanup();

  return 0;
}