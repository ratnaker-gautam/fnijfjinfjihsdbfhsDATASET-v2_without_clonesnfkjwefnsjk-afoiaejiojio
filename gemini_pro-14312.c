//GEMINI-pro DATASET v1.0 Category: Digital Auction System ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <time.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <arpa/inet.h>

#define PORT 12345
#define MAX_CLIENTS 100
#define MAX_ITEMS 1000
#define MAX_BIDS 10000

typedef struct {
    int id;
    char name[256];
    int balance;
} client_t;

typedef struct {
    int id;
    char name[256];
    int starting_price;
    int current_price;
    int highest_bidder;
    int num_bids;
} item_t;

typedef struct {
    int client_id;
    int item_id;
    int bid;
} bid_t;

client_t clients[MAX_CLIENTS];
item_t items[MAX_ITEMS];
bid_t bids[MAX_BIDS];
int num_clients = 0;
int num_items = 0;
int num_bids = 0;

pthread_mutex_t clients_lock = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t items_lock = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t bids_lock = PTHREAD_MUTEX_INITIALIZER;

void handle_client(int client_fd) {
    char buffer[256];
    while (1) {
        int n = read(client_fd, buffer, sizeof(buffer));
        if (n <= 0) {
            break;
        }
        char *command = strtok(buffer, " ");
        if (strcmp(command, "LIST_ITEMS") == 0) {
            pthread_mutex_lock(&items_lock);
            for (int i = 0; i < num_items; i++) {
                char response[256];
                sprintf(response, "ITEM %d %s %d\n", items[i].id, items[i].name, items[i].current_price);
                write(client_fd, response, strlen(response));
            }
            pthread_mutex_unlock(&items_lock);
        } else if (strcmp(command, "BID") == 0) {
            int item_id = atoi(strtok(NULL, " "));
            int bid = atoi(strtok(NULL, " "));
            pthread_mutex_lock(&items_lock);
            pthread_mutex_lock(&bids_lock);
            if (item_id >= 0 && item_id < num_items && bid > items[item_id].current_price) {
                bids[num_bids].client_id = client_fd;
                bids[num_bids].item_id = item_id;
                bids[num_bids].bid = bid;
                items[item_id].current_price = bid;
                items[item_id].highest_bidder = client_fd;
                items[item_id].num_bids++;
                num_bids++;
            }
            pthread_mutex_unlock(&bids_lock);
            pthread_mutex_unlock(&items_lock);
        } else if (strcmp(command, "QUIT") == 0) {
            break;
        }
    }
    close(client_fd);
}

void *client_thread(void *arg) {
    int client_fd = (int) arg;
    handle_client(client_fd);
    return NULL;
}

int main(int argc, char *argv[]) {
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == -1) {
        perror("socket");
        exit(1);
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr *) &server_addr, sizeof(server_addr)) == -1) {
        perror("bind");
        exit(1);
    }

    if (listen(server_fd, MAX_CLIENTS) == -1) {
        perror("listen");
        exit(1);
    }

    while (1) {
        struct sockaddr_in client_addr;
        socklen_t client_addr_len = sizeof(client_addr);
        int client_fd = accept(server_fd, (struct sockaddr *) &client_addr, &client_addr_len);
        if (client_fd == -1) {
            perror("accept");
            continue;
        }
        pthread_t thread;
        pthread_create(&thread, NULL, client_thread, (void *) client_fd);
    }

    close(server_fd);
    return 0;
}