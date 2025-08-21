//GEMINI-pro DATASET v1.0 Category: Intrusion detection system ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

// Defines the maximum number of concurrent connections that the server can handle
#define MAX_CONNECTIONS 10

// Defines the maximum size of the buffer used to receive data from clients
#define MAX_BUFFER_SIZE 1024

// Defines the port number that the server will listen on
#define PORT_NUMBER 5000

// Declares the function that will handle incoming connections
void handle_connection(int client_socket);

// Declares the function that will start the server
void start_server();

// Declares the function that will check if a given IP address is blacklisted
int is_blacklisted(char *ip_address);

// Declares the function that will add a given IP address to the blacklist
void add_to_blacklist(char *ip_address);

// Declares the function that will remove a given IP address from the blacklist
void remove_from_blacklist(char *ip_address);

// Declares the function that will print the contents of the blacklist
void print_blacklist();

// Declares the function that will clear the contents of the blacklist
void clear_blacklist();

// Declares the function that will load the blacklist from a file
void load_blacklist(char *filename);

// Declares the function that will save the blacklist to a file
void save_blacklist(char *filename);

// Defines the blacklist as a global variable
char *blacklist[MAX_CONNECTIONS];

// Defines the number of IP addresses in the blacklist as a global variable
int blacklist_size = 0;

int main() {
  // Starts the server
  start_server();

  return 0;
}

void handle_connection(int client_socket) {
  // Declares the buffer used to receive data from the client
  char buffer[MAX_BUFFER_SIZE];

  // Reads the data from the client
  int bytes_received = recv(client_socket, buffer, MAX_BUFFER_SIZE, 0);

  // Checks if the client has disconnected
  if (bytes_received == 0) {
    printf("Client disconnected\n");
    close(client_socket);
    return;
  }

  // Gets the IP address of the client
  struct sockaddr_in client_address;
  socklen_t client_address_size = sizeof(client_address);
  getsockname(client_socket, (struct sockaddr *)&client_address, &client_address_size);
  char *client_ip_address = inet_ntoa(client_address.sin_addr);

  // Checks if the client's IP address is blacklisted
  if (is_blacklisted(client_ip_address)) {
    printf("Client %s is blacklisted\n", client_ip_address);
    close(client_socket);
    return;
  }

  // Prints the data received from the client
  printf("Client %s sent: %s\n", client_ip_address, buffer);

  // Sends a response to the client
  char *response = "Hello, world!";
  send(client_socket, response, strlen(response), 0);

  // Closes the client socket
  close(client_socket);
}

void start_server() {
  // Creates the server socket
  int server_socket = socket(AF_INET, SOCK_STREAM, 0);

  // Checks if the server socket was created successfully
  if (server_socket == -1) {
    perror("Error creating server socket");
    exit(1);
  }

  // Sets the server socket to be reusable
  int reuseaddr = 1;
  setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &reuseaddr, sizeof(reuseaddr));

  // Binds the server socket to the port number
  struct sockaddr_in server_address;
  server_address.sin_family = AF_INET;
  server_address.sin_addr.s_addr = INADDR_ANY;
  server_address.sin_port = htons(PORT_NUMBER);
  int bind_result = bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address));

  // Checks if the server socket was bound to the port number successfully
  if (bind_result == -1) {
    perror("Error binding server socket to port number");
    exit(1);
  }

  // Listens for incoming connections on the server socket
  int listen_result = listen(server_socket, MAX_CONNECTIONS);

  // Checks if the server socket is listening for incoming connections successfully
  if (listen_result == -1) {
    perror("Error listening for incoming connections");
    exit(1);
  }

  // Accepts incoming connections on the server socket
  while (1) {
    int client_socket = accept(server_socket, NULL, NULL);

    // Checks if the client socket was created successfully
    if (client_socket == -1) {
      perror("Error creating client socket");
      continue;
    }

    // Creates a new thread to handle the incoming connection
    pthread_t thread;
    pthread_create(&thread, NULL, (void *)handle_connection, (void *)client_socket);
  }

  // Closes the server socket
  close(server_socket);
}

int is_blacklisted(char *ip_address) {
  for (int i = 0; i < blacklist_size; i++) {
    if (strcmp(blacklist[i], ip_address) == 0) {
      return 1;
    }
  }

  return 0;
}

void add_to_blacklist(char *ip_address) {
  blacklist[blacklist_size] = strdup(ip_address);
  blacklist_size++;
}

void remove_from_blacklist(char *ip_address) {
  for (int i = 0; i < blacklist_size; i++) {
    if (strcmp(blacklist[i], ip_address) == 0) {
      for (int j = i; j < blacklist_size - 1; j++) {
        blacklist[j] = blacklist[j + 1];
      }
      blacklist_size--;
      break;
    }
  }
}

void print_blacklist() {
  for (int i = 0; i < blacklist_size; i++) {
    printf("%s\n", blacklist[i]);
  }
}

void clear_blacklist() {
  for (int i = 0; i < blacklist_size; i++) {
    free(blacklist[i]);
  }
  blacklist_size = 0;
}

void load_blacklist(char *filename) {
  FILE *file = fopen(filename, "r");

  if (file == NULL) {
    perror("Error opening blacklist file");
    return;
  }

  char line[MAX_BUFFER_SIZE];

  while (fgets(line, MAX_BUFFER_SIZE, file) != NULL) {
    char *ip_address = strtok(line, "\n");

    if (ip_address != NULL) {
      add_to_blacklist(ip_address);
    }
  }

  fclose(file);
}

void save_blacklist(char *filename) {
  FILE *file = fopen(filename, "w");

  if (file == NULL) {
    perror("Error opening blacklist file");
    return;
  }

  for (int i = 0; i < blacklist_size; i++) {
    fprintf(file, "%s\n", blacklist[i]);
  }

  fclose(file);
}