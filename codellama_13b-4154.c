//Code Llama-13B DATASET v1.0 Category: Building a POP3 Client ; Style: decentralized
/*
 * A decentralized POP3 client example program in C
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>

#define POP3_PORT 110
#define POP3_CMD_SIZE 1024
#define POP3_BUF_SIZE 4096

struct pop3_client {
    int sock;
    struct sockaddr_in addr;
    char cmd[POP3_CMD_SIZE];
    char buf[POP3_BUF_SIZE];
};

void pop3_client_init(struct pop3_client *client, const char *host, const char *port) {
    // Initialize the socket
    client->sock = socket(AF_INET, SOCK_STREAM, 0);
    if (client->sock < 0) {
        perror("socket");
        exit(1);
    }

    // Initialize the address
    client->addr.sin_family = AF_INET;
    client->addr.sin_port = htons(port);
    inet_pton(AF_INET, host, &client->addr.sin_addr);

    // Connect to the server
    if (connect(client->sock, (struct sockaddr *)&client->addr, sizeof(client->addr)) < 0) {
        perror("connect");
        exit(1);
    }
}

void pop3_client_send_cmd(struct pop3_client *client, const char *cmd) {
    // Send the command
    int n = write(client->sock, cmd, strlen(cmd));
    if (n < 0) {
        perror("write");
        exit(1);
    }
}

void pop3_client_recv_response(struct pop3_client *client) {
    // Receive the response
    int n = read(client->sock, client->buf, POP3_BUF_SIZE);
    if (n < 0) {
        perror("read");
        exit(1);
    }
}

void pop3_client_quit(struct pop3_client *client) {
    // Send the quit command
    pop3_client_send_cmd(client, "QUIT");

    // Receive the response
    pop3_client_recv_response(client);

    // Close the socket
    close(client->sock);
}

int main(int argc, char **argv) {
    // Check the number of arguments
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <host> <port>\n", argv[0]);
        exit(1);
    }

    // Initialize the client
    struct pop3_client client;
    pop3_client_init(&client, argv[1], argv[2]);

    // Send the USER command
    pop3_client_send_cmd(&client, "USER <user>");

    // Receive the response
    pop3_client_recv_response(&client);

    // Send the PASS command
    pop3_client_send_cmd(&client, "PASS <password>");

    // Receive the response
    pop3_client_recv_response(&client);

    // Send the STAT command
    pop3_client_send_cmd(&client, "STAT");

    // Receive the response
    pop3_client_recv_response(&client);

    // Send the LIST command
    pop3_client_send_cmd(&client, "LIST");

    // Receive the response
    pop3_client_recv_response(&client);

    // Send the RETR command
    pop3_client_send_cmd(&client, "RETR 1");

    // Receive the response
    pop3_client_recv_response(&client);

    // Send the DELE command
    pop3_client_send_cmd(&client, "DELE 1");

    // Receive the response
    pop3_client_recv_response(&client);

    // Send the RSET command
    pop3_client_send_cmd(&client, "RSET");

    // Receive the response
    pop3_client_recv_response(&client);

    // Send the NOOP command
    pop3_client_send_cmd(&client, "NOOP");

    // Receive the response
    pop3_client_recv_response(&client);

    // Send the QUIT command
    pop3_client_quit(&client);

    return 0;
}