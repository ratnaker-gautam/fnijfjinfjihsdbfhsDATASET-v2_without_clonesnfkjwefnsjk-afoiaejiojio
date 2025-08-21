//GEMINI-pro DATASET v1.0 Category: Building a POP3 Client ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define PORT 110
#define MAX_BUF_SIZE 1024

int main() {
    // 1. Create a socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Failed to create socket");
        exit(1);
    }

    // 2. Set up the server address
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // 3. Connect to the server
    int ret = connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr));
    if (ret < 0) {
        perror("Failed to connect to server");
        exit(1);
    }

    // 4. Send the USER command
    char user_cmd[] = "USER username\r\n";
    ret = send(sock, user_cmd, strlen(user_cmd), 0);
    if (ret < 0) {
        perror("Failed to send USER command");
        exit(1);
    }

    // 5. Receive the server response
    char buf[MAX_BUF_SIZE];
    memset(buf, 0, MAX_BUF_SIZE);
    ret = recv(sock, buf, MAX_BUF_SIZE, 0);
    if (ret < 0) {
        perror("Failed to receive server response");
        exit(1);
    }

    // 6. Print the server response
    printf("Server response: %s", buf);

    // 7. Send the PASS command
    char pass_cmd[] = "PASS password\r\n";
    ret = send(sock, pass_cmd, strlen(pass_cmd), 0);
    if (ret < 0) {
        perror("Failed to send PASS command");
        exit(1);
    }

    // 8. Receive the server response
    memset(buf, 0, MAX_BUF_SIZE);
    ret = recv(sock, buf, MAX_BUF_SIZE, 0);
    if (ret < 0) {
        perror("Failed to receive server response");
        exit(1);
    }

    // 9. Print the server response
    printf("Server response: %s", buf);

    // 10. Send the LIST command
    char list_cmd[] = "LIST\r\n";
    ret = send(sock, list_cmd, strlen(list_cmd), 0);
    if (ret < 0) {
        perror("Failed to send LIST command");
        exit(1);
    }

    // 11. Receive the server response
    memset(buf, 0, MAX_BUF_SIZE);
    ret = recv(sock, buf, MAX_BUF_SIZE, 0);
    if (ret < 0) {
        perror("Failed to receive server response");
        exit(1);
    }

    // 12. Print the server response
    printf("Server response: %s", buf);

    // 13. Send the RETR command
    char retr_cmd[MAX_BUF_SIZE];
    snprintf(retr_cmd, MAX_BUF_SIZE, "RETR 1\r\n");
    ret = send(sock, retr_cmd, strlen(retr_cmd), 0);
    if (ret < 0) {
        perror("Failed to send RETR command");
        exit(1);
    }

    // 14. Receive the server response
    memset(buf, 0, MAX_BUF_SIZE);
    ret = recv(sock, buf, MAX_BUF_SIZE, 0);
    if (ret < 0) {
        perror("Failed to receive server response");
        exit(1);
    }

    // 15. Print the server response
    printf("Server response: %s", buf);

    // 16. Send the QUIT command
    char quit_cmd[] = "QUIT\r\n";
    ret = send(sock, quit_cmd, strlen(quit_cmd), 0);
    if (ret < 0) {
        perror("Failed to send QUIT command");
        exit(1);
    }

    // 17. Close the socket
    close(sock);

    return 0;
}