//Code Llama-13B DATASET v1.0 Category: Building a POP3 Client ; Style: sophisticated
/*
 * pop3_client.c
 *
 * A POP3 client program that interacts with a POP3 server.
 */

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define POP3_PORT 110
#define POP3_CMD_USER "USER"
#define POP3_CMD_PASS "PASS"
#define POP3_CMD_STAT "STAT"
#define POP3_CMD_LIST "LIST"
#define POP3_CMD_RETR "RETR"
#define POP3_CMD_DELE "DELE"
#define POP3_CMD_NOOP "NOOP"
#define POP3_CMD_QUIT "QUIT"

/* Function to send a command to the server */
void send_cmd(int sock, char *cmd, char *arg) {
    char buf[1024];
    snprintf(buf, sizeof(buf), "%s %s\r\n", cmd, arg);
    write(sock, buf, strlen(buf));
}

/* Function to receive a response from the server */
void recv_resp(int sock, char *resp) {
    char buf[1024];
    read(sock, buf, sizeof(buf));
    strcpy(resp, buf);
}

/* Function to parse a response from the server */
void parse_resp(char *resp) {
    char *token = strtok(resp, " ");
    if (token != NULL) {
        printf("%s\n", token);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: %s <server> <username>\n", argv[0]);
        return 1;
    }

    char *server = argv[1];
    char *username = argv[2];
    char cmd[1024];
    char resp[1024];

    /* Create a socket and connect to the server */
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(POP3_PORT);
    inet_pton(AF_INET, server, &server_addr.sin_addr);
    connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr));

    /* Send the USER command */
    send_cmd(sock, POP3_CMD_USER, username);

    /* Receive the response */
    recv_resp(sock, resp);

    /* Parse the response */
    parse_resp(resp);

    /* Send the PASS command */
    send_cmd(sock, POP3_CMD_PASS, "password");

    /* Receive the response */
    recv_resp(sock, resp);

    /* Parse the response */
    parse_resp(resp);

    /* Send the STAT command */
    send_cmd(sock, POP3_CMD_STAT, "");

    /* Receive the response */
    recv_resp(sock, resp);

    /* Parse the response */
    parse_resp(resp);

    /* Send the LIST command */
    send_cmd(sock, POP3_CMD_LIST, "");

    /* Receive the response */
    recv_resp(sock, resp);

    /* Parse the response */
    parse_resp(resp);

    /* Send the RETR command */
    send_cmd(sock, POP3_CMD_RETR, "1");

    /* Receive the response */
    recv_resp(sock, resp);

    /* Parse the response */
    parse_resp(resp);

    /* Send the DELE command */
    send_cmd(sock, POP3_CMD_DELE, "1");

    /* Receive the response */
    recv_resp(sock, resp);

    /* Parse the response */
    parse_resp(resp);

    /* Send the NOOP command */
    send_cmd(sock, POP3_CMD_NOOP, "");

    /* Receive the response */
    recv_resp(sock, resp);

    /* Parse the response */
    parse_resp(resp);

    /* Send the QUIT command */
    send_cmd(sock, POP3_CMD_QUIT, "");

    /* Receive the response */
    recv_resp(sock, resp);

    /* Parse the response */
    parse_resp(resp);

    /* Close the socket */
    close(sock);

    return 0;
}