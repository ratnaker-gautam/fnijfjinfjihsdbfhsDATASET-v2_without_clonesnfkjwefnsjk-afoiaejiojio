//Code Llama-13B DATASET v1.0 Category: Building a POP3 Client ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/types.h>

#define POP3_PORT 110
#define BUFFER_SIZE 1024
#define MAX_MSG_SIZE 1024

struct pop3_message {
    int msg_id;
    int msg_size;
    char *msg_content;
};

struct pop3_client {
    int socket_fd;
    struct sockaddr_in server_addr;
    struct sockaddr_in client_addr;
};

void pop3_init(struct pop3_client *client) {
    client->socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    client->server_addr.sin_family = AF_INET;
    client->server_addr.sin_port = htons(POP3_PORT);
    client->server_addr.sin_addr.s_addr = INADDR_ANY;
    client->client_addr.sin_family = AF_INET;
    client->client_addr.sin_port = htons(0);
    client->client_addr.sin_addr.s_addr = INADDR_ANY;
}

int pop3_connect(struct pop3_client *client) {
    return connect(client->socket_fd, (struct sockaddr *)&client->server_addr, sizeof(client->server_addr));
}

int pop3_login(struct pop3_client *client, char *username, char *password) {
    char buffer[BUFFER_SIZE];
    sprintf(buffer, "USER %s\r\n", username);
    send(client->socket_fd, buffer, strlen(buffer), 0);
    recv(client->socket_fd, buffer, BUFFER_SIZE, 0);
    sprintf(buffer, "PASS %s\r\n", password);
    send(client->socket_fd, buffer, strlen(buffer), 0);
    recv(client->socket_fd, buffer, BUFFER_SIZE, 0);
    return 0;
}

int pop3_list(struct pop3_client *client) {
    char buffer[BUFFER_SIZE];
    sprintf(buffer, "LIST\r\n");
    send(client->socket_fd, buffer, strlen(buffer), 0);
    recv(client->socket_fd, buffer, BUFFER_SIZE, 0);
    return 0;
}

int pop3_retr(struct pop3_client *client, int msg_id) {
    char buffer[BUFFER_SIZE];
    sprintf(buffer, "RETR %d\r\n", msg_id);
    send(client->socket_fd, buffer, strlen(buffer), 0);
    recv(client->socket_fd, buffer, BUFFER_SIZE, 0);
    return 0;
}

int pop3_quit(struct pop3_client *client) {
    char buffer[BUFFER_SIZE];
    sprintf(buffer, "QUIT\r\n");
    send(client->socket_fd, buffer, strlen(buffer), 0);
    recv(client->socket_fd, buffer, BUFFER_SIZE, 0);
    close(client->socket_fd);
    return 0;
}

int main(int argc, char *argv[]) {
    struct pop3_client client;
    pop3_init(&client);
    pop3_connect(&client);
    pop3_login(&client, "user", "pass");
    pop3_list(&client);
    pop3_retr(&client, 1);
    pop3_quit(&client);
    return 0;
}