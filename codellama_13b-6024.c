//Code Llama-13B DATASET v1.0 Category: Smart home light control ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <signal.h>
#include <time.h>
#include <errno.h>

#define MAX_MSG_SIZE 1024
#define LISTEN_BACKLOG 10
#define PORT 8080
#define TIMEOUT 5
#define ON 1
#define OFF 0

typedef struct {
  int state;
  time_t last_changed;
} light_state_t;

typedef struct {
  char *name;
  light_state_t state;
} light_t;

void handle_signal(int signal) {
  printf("Received signal %d\n", signal);
  exit(0);
}

void handle_timeout(int signal) {
  printf("Received timeout signal\n");
  exit(0);
}

void handle_client(int client_fd) {
  char buffer[MAX_MSG_SIZE];
  ssize_t read_size;
  light_t *light;
  light_state_t state;

  read_size = read(client_fd, buffer, MAX_MSG_SIZE);
  if (read_size < 0) {
    perror("read");
    exit(1);
  }

  printf("Received message: %s\n", buffer);

  light = (light_t *)malloc(sizeof(light_t));
  if (!light) {
    perror("malloc");
    exit(1);
  }

  light->name = "living_room";
  light->state.state = OFF;
  light->state.last_changed = time(NULL);

  state = light->state;
  state.state = ON;
  state.last_changed = time(NULL);
  light->state = state;

  printf("Light %s is now %s\n", light->name, (light->state.state == ON) ? "on" : "off");

  free(light);
}

int main() {
  int server_fd;
  struct sockaddr_in server_address;
  struct sockaddr_in client_address;
  socklen_t client_len = sizeof(client_address);
  int client_fd;
  sigset_t sigset;
  struct sigaction act;
  sigemptyset(&sigset);
  sigaddset(&sigset, SIGINT);
  sigaddset(&sigset, SIGTERM);
  act.sa_handler = handle_signal;
  act.sa_mask = sigset;
  act.sa_flags = 0;
  sigaction(SIGINT, &act, NULL);
  sigaction(SIGTERM, &act, NULL);
  sigemptyset(&sigset);
  sigaddset(&sigset, SIGALRM);
  act.sa_handler = handle_timeout;
  act.sa_mask = sigset;
  act.sa_flags = 0;
  sigaction(SIGALRM, &act, NULL);
  sigemptyset(&sigset);
  sigprocmask(SIG_BLOCK, &sigset, NULL);

  server_fd = socket(AF_INET, SOCK_STREAM, 0);
  if (server_fd < 0) {
    perror("socket");
    exit(1);
  }

  server_address.sin_family = AF_INET;
  server_address.sin_port = htons(PORT);
  server_address.sin_addr.s_addr = INADDR_ANY;

  if (bind(server_fd, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
    perror("bind");
    exit(1);
  }

  if (listen(server_fd, LISTEN_BACKLOG) < 0) {
    perror("listen");
    exit(1);
  }

  printf("Server started\n");

  while (1) {
    alarm(TIMEOUT);
    client_fd = accept(server_fd, (struct sockaddr *)&client_address, &client_len);
    if (client_fd < 0) {
      perror("accept");
      exit(1);
    }
    handle_client(client_fd);
    close(client_fd);
  }

  return 0;
}