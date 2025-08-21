//GPT-4o-mini DATASET v1.0 Category: Building a POP3 Client ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <event2/event.h>
#include <event2/bufferevent.h>
#include <unistd.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 1024

struct pop3_client {
    struct bufferevent *bufev;
    char *hostname;
    char *username;
    char *password;
};

void read_cb(struct bufferevent *bev, void *ctx) {
    struct pop3_client *client = (struct pop3_client *)ctx;
    char buf[BUFFER_SIZE];
    size_t n;

    while ((n = bufferevent_read(bev, buf, sizeof(buf) - 1)) > 0) {
        buf[n] = '\0';
        printf("Received: %s\n", buf);
    }

    if (strstr(buf, "+OK") != NULL) {
        // Commands after successful connection or operation...
    }
}

void write_cb(struct bufferevent *bev, void *ctx) {
    // Optionally handle write events
}

void event_cb(struct bufferevent *bev, short events, void *ctx) {
    if (events & BEV_EVENT_ERROR) {
        perror("Error on bufferevent");
        bufferevent_free(bev);
    }
    if (events & BEV_EVENT_EOF) {
        printf("Connection closed.\n");
        bufferevent_free(bev);
    }
}

void send_command(struct pop3_client *client, const char *command) {
    bufferevent_write(client->bufev, command, strlen(command));
}

void connect_cb(evutil_socket_t fd, short events, void *arg) {
    struct pop3_client *client = (struct pop3_client *)arg;

    printf("Connected to POP3 server.\n");
    char auth_cmd[BUFFER_SIZE];
    snprintf(auth_cmd, sizeof(auth_cmd), "USER %s\r\n", client->username);
    send_command(client, auth_cmd);
}

int main(int argc, char **argv) {
    if (argc != 4) {
        fprintf(stderr, "Usage: %s <hostname> <username> <password>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    struct pop3_client client;
    client.hostname = argv[1];
    client.username = argv[2];
    client.password = argv[3];

    struct event_base *base = event_base_new();
    if (!base) {
        fprintf(stderr, "Could not initialize libevent!\n");
        return 1;
    }

    struct sockaddr_in serv_addr;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(110); // POP3 default port
    inet_pton(AF_INET, client.hostname, &serv_addr.sin_addr);

    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) != 0) {
        perror("Connection to server failed");
        return 1;
    }
    
    client.bufev = bufferevent_socket_new(base, sockfd, BEV_OPT_CLOSE_ON_FREE);
    if (!client.bufev) {
        fprintf(stderr, "Error initializing bufferevent.\n");
        return 1;
    }

    bufferevent_setcb(client.bufev, read_cb, write_cb, event_cb, &client);
    bufferevent_enable(client.bufev, EV_READ | EV_WRITE);
    
    struct event *connect_event = event_new(base, sockfd, EV_READ | EV_WRITE, connect_cb, &client);
    event_add(connect_event, NULL);
    event_base_dispatch(base);

    event_free(connect_event);
    bufferevent_free(client.bufev);
    event_base_free(base);

    return 0;
}