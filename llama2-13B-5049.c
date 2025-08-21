//LLAMA2-13B DATASET v1.0 Category: System event logger ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <syslog.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_EVENT_LEN 1024
#define MAX_LOG_LEVEL 8

typedef struct {
    int severity;
    char *message;
} event_t;

typedef struct {
    int sock;
    int client_count;
    event_t events[10];
} server_t;

server_t *server;

void init_server(void) {
    server = malloc(sizeof(server_t));
    server->sock = socket(AF_INET, SOCK_STREAM, 0);
    server->client_count = 0;
    memset(server->events, 0, sizeof(server->events));
}

void handle_client(int sock) {
    char buffer[1024];
    int client_len = recv(sock, buffer, 1024, 0);
    if (client_len > 0) {
        char *message = buffer;
        int severity = atoi(message);
        if (severity > MAX_LOG_LEVEL) {
            severity = MAX_LOG_LEVEL;
        }
        event_t *event = malloc(sizeof(event_t));
        event->severity = severity;
        event->message = message;
        server->events[server->client_count++] = *event;
        if (server->client_count >= sizeof(server->events) / sizeof(server->events[0])) {
            server->client_count = 0;
            for (int i = 0; i < 10; i++) {
                log_event(server->events[i].severity, server->events[i].message);
            }
            server->events[0] = *event;
        }
    }
}

void log_event(int severity, char *message) {
    if (severity > 0) {
        switch (severity) {
            case 1:
                syslog(LOG_EMERG, "%s", message);
                break;
            case 2:
                syslog(LOG_ALERT, "%s", message);
                break;
            case 3:
                syslog(LOG_CRIT, "%s", message);
                break;
            case 4:
                syslog(LOG_ERR, "%s", message);
                break;
            case 5:
                syslog(LOG_WARNING, "%s", message);
                break;
            case 6:
                syslog(LOG_NOTICE, "%s", message);
                break;
            case 7:
                syslog(LOG_INFO, "%s", message);
                break;
            case 8:
                syslog(LOG_DEBUG, "%s", message);
                break;
        }
    }
}

int main(void) {
    init_server();
    socklen_t client_len = sizeof(server->sock);
    struct sockaddr_in client_addr;
    memset(&client_addr, 0, sizeof(client_addr));
    client_addr.sin_family = AF_INET;
    client_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    client_addr.sin_port = htons(1234);
    listen(server->sock, 3);
    while (1) {
        int sock = accept(server->sock, (struct sockaddr *)&client_addr, &client_len);
        handle_client(sock);
        close(sock);
    }
    return 0;
}