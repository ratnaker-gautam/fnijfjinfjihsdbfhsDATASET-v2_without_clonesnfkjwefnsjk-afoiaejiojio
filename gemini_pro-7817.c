//GEMINI-pro DATASET v1.0 Category: Electronic Voting System ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <pthread.h>

#define MAX_VOTES 100
#define MAX_CANDIDATES 10

typedef struct {
  int id;
  char name[100];
  int votes;
} Candidate;

Candidate candidates[MAX_CANDIDATES];
int num_candidates = 0;

int server_socket;

void *handle_client(void *arg) {
  int client_socket = *((int *)arg);
  free(arg);

  // Receive the candidate ID from the client
  int candidate_id;
  recv(client_socket, &candidate_id, sizeof(int), 0);

  // Increment the vote count for the candidate
  candidates[candidate_id - 1].votes++;

  // Send the updated vote count back to the client
  send(client_socket, &candidates[candidate_id - 1].votes, sizeof(int), 0);

  // Close the client socket
  close(client_socket);

  return NULL;
}

int main() {
  // Set up the server socket
  server_socket = socket(AF_INET, SOCK_STREAM, 0);
  if (server_socket == -1) {
    perror("socket");
    return 1;
  }

  struct sockaddr_in server_address;
  memset(&server_address, 0, sizeof(server_address));
  server_address.sin_family = AF_INET;
  server_address.sin_port = htons(8080);
  server_address.sin_addr.s_addr = htonl(INADDR_ANY);

  if (bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address)) == -1) {
    perror("bind");
    return 1;
  }

  if (listen(server_socket, 5) == -1) {
    perror("listen");
    return 1;
  }

  // Set up the candidates
  strcpy(candidates[0].name, "John Smith");
  strcpy(candidates[1].name, "Jane Doe");
  strcpy(candidates[2].name, "Bob Jones");

  // Main loop
  while (1) {
    // Accept a client connection
    int client_socket = accept(server_socket, NULL, NULL);
    if (client_socket == -1) {
      perror("accept");
      continue;
    }

    // Create a thread to handle the client
    pthread_t thread;
    int *arg = malloc(sizeof(int));
    *arg = client_socket;
    if (pthread_create(&thread, NULL, handle_client, arg) != 0) {
      perror("pthread_create");
      close(client_socket);
      continue;
    }
  }

  // Close the server socket
  close(server_socket);

  return 0;
}