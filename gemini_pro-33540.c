//GEMINI-pro DATASET v1.0 Category: Digital Auction System ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 8080
#define MAX_CLIENTS 100

int clients[MAX_CLIENTS];
int num_clients = 0;

struct auction_item {
  char name[100];
  float current_bid;
  int owner;
};

struct auction_item items[100];
int num_items = 0;

void add_item(char *name, float starting_bid) {
  strcpy(items[num_items].name, name);
  items[num_items].current_bid = starting_bid;
  items[num_items].owner = -1;
  num_items++;
}

void handle_client(int client_fd) {
  char buffer[1024];
  int n;

  while ((n = read(client_fd, buffer, sizeof(buffer))) > 0) {
    buffer[n] = '\0';

    char *command = strtok(buffer, " ");

    if (strcmp(command, "LIST") == 0) {
      for (int i = 0; i < num_items; i++) {
        write(client_fd, items[i].name, strlen(items[i].name));
        write(client_fd, " ", 1);
        char price[100];
        sprintf(price, "%f", items[i].current_bid);
        write(client_fd, price, strlen(price));
        write(client_fd, "\n", 1);
      }
    } else if (strcmp(command, "BID") == 0) {
      char *item_name = strtok(NULL, " ");
      char *bid_amount = strtok(NULL, " ");
      float bid = atof(bid_amount);

      int item_index = -1;
      for (int i = 0; i < num_items; i++) {
        if (strcmp(items[i].name, item_name) == 0) {
          item_index = i;
          break;
        }
      }

      if (item_index == -1) {
        write(client_fd, "Item not found\n", strlen("Item not found\n"));
      } else {
        if (bid > items[item_index].current_bid) {
          items[item_index].current_bid = bid;
          items[item_index].owner = client_fd;
          write(client_fd, "Bid accepted\n", strlen("Bid accepted\n"));
        } else {
          write(client_fd, "Bid too low\n", strlen("Bid too low\n"));
        }
      }
    } else {
      write(client_fd, "Unknown command\n", strlen("Unknown command\n"));
    }
  }

  close(client_fd);
}

int main() {
  int server_fd, new_client_fd;
  struct sockaddr_in server_addr, client_addr;
  socklen_t client_addr_len;

  server_fd = socket(AF_INET, SOCK_STREAM, 0);
  if (server_fd < 0) {
    perror("socket");
    exit(1);
  }

  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = INADDR_ANY;
  server_addr.sin_port = htons(PORT);

  if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("bind");
    exit(1);
  }

  if (listen(server_fd, MAX_CLIENTS) < 0) {
    perror("listen");
    exit(1);
  }

  add_item("Painting", 100.0);
  add_item("Sculpture", 200.0);
  add_item("Vase", 300.0);

  while (1) {
    client_addr_len = sizeof(client_addr);
    new_client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &client_addr_len);
    if (new_client_fd < 0) {
      perror("accept");
      continue;
    }

    if (num_clients < MAX_CLIENTS) {
      clients[num_clients] = new_client_fd;
      num_clients++;

      pthread_t thread;
      pthread_create(&thread, NULL, (void *)handle_client, (void *)new_client_fd);
    } else {
      write(new_client_fd, "Server is full\n", strlen("Server is full\n"));
      close(new_client_fd);
    }
  }

  close(server_fd);

  return 0;
}