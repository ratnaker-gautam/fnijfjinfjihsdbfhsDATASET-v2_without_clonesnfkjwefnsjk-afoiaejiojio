//Code Llama-13B DATASET v1.0 Category: Building a POP3 Client ; Style: ephemeral
/*
 * Building a POP3 Client example program in a ephemeral style
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <unistd.h>

#define POP3_PORT 110
#define MAX_LINE_LEN 1024
#define MAX_MSG_LEN 1024

int main(int argc, char *argv[]) {
    // Check if the user has provided the hostname and the mailbox name
    if (argc != 3) {
        printf("Usage: %s hostname mailbox\n", argv[0]);
        return 1;
    }

    // Create a socket for the POP3 connection
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket");
        return 1;
    }

    // Set up the POP3 server address
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(POP3_PORT);
    server_addr.sin_addr.s_addr = inet_addr(argv[1]);

    // Connect to the POP3 server
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect");
        return 1;
    }

    // Send the USER command
    char user_cmd[MAX_LINE_LEN];
    sprintf(user_cmd, "USER %s\r\n", argv[2]);
    if (send(sock, user_cmd, strlen(user_cmd), 0) < 0) {
        perror("send");
        return 1;
    }

    // Read the server response
    char server_response[MAX_LINE_LEN];
    if (recv(sock, server_response, MAX_LINE_LEN, 0) < 0) {
        perror("recv");
        return 1;
    }
    printf("Server response: %s\n", server_response);

    // Send the PASS command
    char pass_cmd[MAX_LINE_LEN];
    sprintf(pass_cmd, "PASS %s\r\n", argv[2]);
    if (send(sock, pass_cmd, strlen(pass_cmd), 0) < 0) {
        perror("send");
        return 1;
    }

    // Read the server response
    if (recv(sock, server_response, MAX_LINE_LEN, 0) < 0) {
        perror("recv");
        return 1;
    }
    printf("Server response: %s\n", server_response);

    // Send the STAT command
    char stat_cmd[MAX_LINE_LEN];
    sprintf(stat_cmd, "STAT\r\n");
    if (send(sock, stat_cmd, strlen(stat_cmd), 0) < 0) {
        perror("send");
        return 1;
    }

    // Read the server response
    if (recv(sock, server_response, MAX_LINE_LEN, 0) < 0) {
        perror("recv");
        return 1;
    }
    printf("Server response: %s\n", server_response);

    // Send the LIST command
    char list_cmd[MAX_LINE_LEN];
    sprintf(list_cmd, "LIST\r\n");
    if (send(sock, list_cmd, strlen(list_cmd), 0) < 0) {
        perror("send");
        return 1;
    }

    // Read the server response
    if (recv(sock, server_response, MAX_LINE_LEN, 0) < 0) {
        perror("recv");
        return 1;
    }
    printf("Server response: %s\n", server_response);

    // Send the RETR command for each message
    char retr_cmd[MAX_LINE_LEN];
    sprintf(retr_cmd, "RETR %d\r\n", 1);
    if (send(sock, retr_cmd, strlen(retr_cmd), 0) < 0) {
        perror("send");
        return 1;
    }

    // Read the server response
    if (recv(sock, server_response, MAX_LINE_LEN, 0) < 0) {
        perror("recv");
        return 1;
    }
    printf("Server response: %s\n", server_response);

    // Send the DELE command for each message
    char dele_cmd[MAX_LINE_LEN];
    sprintf(dele_cmd, "DELE %d\r\n", 1);
    if (send(sock, dele_cmd, strlen(dele_cmd), 0) < 0) {
        perror("send");
        return 1;
    }

    // Read the server response
    if (recv(sock, server_response, MAX_LINE_LEN, 0) < 0) {
        perror("recv");
        return 1;
    }
    printf("Server response: %s\n", server_response);

    // Send the QUIT command
    char quit_cmd[MAX_LINE_LEN];
    sprintf(quit_cmd, "QUIT\r\n");
    if (send(sock, quit_cmd, strlen(quit_cmd), 0) < 0) {
        perror("send");
        return 1;
    }

    // Read the server response
    if (recv(sock, server_response, MAX_LINE_LEN, 0) < 0) {
        perror("recv");
        return 1;
    }
    printf("Server response: %s\n", server_response);

    return 0;
}