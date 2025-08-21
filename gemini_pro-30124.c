//GEMINI-pro DATASET v1.0 Category: Building a FTP Client ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main()
{
    // Create a socket.
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Connect to the FTP server.
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(21);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    if (connect(sock, (struct sockaddr *) &server_addr, sizeof(server_addr)) == -1) {
        perror("connect");
        return EXIT_FAILURE;
    }

    // Send the USER command to the FTP server.
    char *user_cmd = "USER anonymous\n";
    if (send(sock, user_cmd, strlen(user_cmd), 0) == -1) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Receive the response from the FTP server.
    char response[1024];
    if (recv(sock, response, sizeof(response), 0) == -1) {
        perror("recv");
        return EXIT_FAILURE;
    }

    // Print the response to the screen.
    printf("%s", response);

    // Send the PASS command to the FTP server.
    char *pass_cmd = "PASS anonymous@example.com\n";
    if (send(sock, pass_cmd, strlen(pass_cmd), 0) == -1) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Receive the response from the FTP server.
    if (recv(sock, response, sizeof(response), 0) == -1) {
        perror("recv");
        return EXIT_FAILURE;
    }

    // Print the response to the screen.
    printf("%s", response);

    // Send the LIST command to the FTP server.
    char *list_cmd = "LIST\n";
    if (send(sock, list_cmd, strlen(list_cmd), 0) == -1) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Receive the response from the FTP server.
    while (recv(sock, response, sizeof(response), 0) > 0) {
        // Print the response to the screen.
        printf("%s", response);
    }

    // Close the socket.
    close(sock);

    return EXIT_SUCCESS;
}