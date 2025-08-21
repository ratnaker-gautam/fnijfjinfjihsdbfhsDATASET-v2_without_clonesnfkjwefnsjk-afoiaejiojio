//LLAMA2-13B DATASET v1.0 Category: Firewall ; Style: Ken Thompson
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/ip.h>
#include <arpa/inet.h>

#define MAX_CONN 1024
#define MAX_PACKET 1024

struct conn {
    int sock;
    struct sockaddr_in client;
    char buffer[MAX_PACKET];
};

void init_conn(struct conn *conn) {
    conn->sock = socket(AF_INET, SOCK_STREAM, 0);
    memset(&conn->client, 0, sizeof(struct sockaddr_in));
    conn->buffer[0] = 0;
}

void handle_connection(struct conn *conn) {
    char buffer[MAX_PACKET];
    socklen_t client_len = sizeof(struct sockaddr_in);
    int client_fd;

    // Accept connection
    client_fd = accept(conn->sock, (struct sockaddr *)&conn->client, &client_len);
    if (client_fd < 0) {
        perror("Accept failed");
        return;
    }

    // Read client packet
    read(client_fd, buffer, MAX_PACKET);
    printf("Received packet: %s\n", buffer);

    // Check if packet is a SYN packet
    if (strcmp(buffer, "SYN") == 0) {
        // Send ACK packet
        char ack_buffer[MAX_PACKET];
        sprintf(ack_buffer, "ACK");
        send(client_fd, ack_buffer, strlen(ack_buffer), 0);
    } else {
        // Drop packet
        printf("Dropping invalid packet\n");
    }

    // Close connection
    close(client_fd);
}

int main() {
    struct conn conn;

    // Initialize connection
    init_conn(&conn);

    // Listen for incoming connections
    listen(conn.sock, 3);

    // Loop forever
    while (1) {
        // Accept connection
        handle_connection(&conn);
    }

    return 0;
}