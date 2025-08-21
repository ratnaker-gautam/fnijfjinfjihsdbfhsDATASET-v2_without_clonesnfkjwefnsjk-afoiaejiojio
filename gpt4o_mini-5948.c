//GPT-4o-mini DATASET v1.0 Category: TCP/IP Programming ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <event2/event.h>
#include <event2/listener.h>
#include <event2/buffer.h>
#include <unistd.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void echo_cb(evutil_socket_t fd, short events, void *arg);
void accept_conn_cb(struct evconnlistener *listener, evutil_socket_t fd,
                    struct sockaddr *address, int socklen, void *ctx);
void error_cb(struct evconnlistener *listener, void *ctx);

int main() {
    struct event_base *base;
    struct evconnlistener *listener;
    struct sockaddr_in server_addr;

    // Initialize the event library
    base = event_base_new();
    if (!base) {
        perror("Could not initialize libevent!");
        return 1;
    }

    // Create a listener
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(PORT);

    listener = evconnlistener_new_bind(base, accept_conn_cb, NULL,
                                        LEV_OPT_REUSEABLE | LEV_OPT_CLOSE_ON_FREE,
                                        -1, (struct sockaddr *)&server_addr, sizeof(server_addr));

    if (!listener) {
        perror("Could not create a listener!");
        return 1;
    }
    
    evconnlistener_set_error_cb(listener, error_cb);

    // Start the event loop
    event_base_dispatch(base);

    // Cleanup
    evconnlistener_free(listener);
    event_base_free(base);

    return 0;
}

void accept_conn_cb(struct evconnlistener *listener, evutil_socket_t fd,
                    struct sockaddr *address, int socklen, void *ctx) {
    struct event_base *base = evconnlistener_get_base(listener);
    struct event *read_event = event_new(base, fd, EV_READ | EV_PERSIST, echo_cb, (void *)(intptr_t)fd);

    if (!read_event) {
        perror("Could not create read event!");
        close(fd); // Close the socket when event creation fails
        return;
    }

    event_add(read_event, NULL); // Add the event to the base
}

void echo_cb(evutil_socket_t fd, short events, void *arg) {
    char buffer[BUFFER_SIZE];
    int n;

    n = recv(fd, buffer, sizeof(buffer), 0);
    if (n <= 0) {
        // If recv returns 0 or -1, close the connection
        if (n == 0) {
            printf("Connection closed by client.\n");
        } else {
            perror("recv error");
        }
        close(fd);
        return;
    }

    buffer[n] = '\0'; // Null-terminate the received data
    printf("Received: %s", buffer);

    // Echo back the received data
    send(fd, buffer, n, 0);
}

void error_cb(struct evconnlistener *listener, void *ctx) {
    int err = EVUTIL_SOCKET_ERROR();
    fprintf(stderr, "Got an error %d on the listener. Shutting down.\n", err);
    event_base_loopbreak(evconnlistener_get_base(listener));
}