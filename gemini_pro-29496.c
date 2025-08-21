//GEMINI-pro DATASET v1.0 Category: Building a POP3 Client ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define POP3_PORT 110
#define POP3_QUIT "-QUIT\r\n"
#define POP3_USER "USER %s\r\n"
#define POP3_PASS "PASS %s\r\n"
#define POP3_LIST "LIST\r\n"
#define POP3_RETR "RETR %d\r\n"
#define POP3_DELE "DELE %d\r\n"
#define POP3_RSET "RSET\r\n"

int main(int argc, char **argv) {
    if (argc != 4) {
        printf("Usage: %s <server> <username> <password>\n", argv[0]);
        return EXIT_FAILURE;
    }

    char *server = argv[1];
    char *username = argv[2];
    char *password = argv[3];

    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Connect to the POP3 server
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(POP3_PORT);
    if (inet_pton(AF_INET, server, &server_addr.sin_addr) != 1) {
        perror("inet_pton");
        close(sockfd);
        return EXIT_FAILURE;
    }

    if (connect(sockfd, (struct sockaddr *) &server_addr, sizeof(server_addr)) == -1) {
        perror("connect");
        close(sockfd);
        return EXIT_FAILURE;
    }

    // Read the welcome message
    char buf[1024];
    if (read(sockfd, buf, sizeof(buf)) == -1) {
        perror("read");
        close(sockfd);
        return EXIT_FAILURE;
    }

    printf("Welcome message: %s", buf);

    // Send the USER command
    char user_cmd[1024];
    snprintf(user_cmd, sizeof(user_cmd), POP3_USER, username);
    if (send(sockfd, user_cmd, strlen(user_cmd), 0) == -1) {
        perror("send");
        close(sockfd);
        return EXIT_FAILURE;
    }

    // Read the response to the USER command
    if (read(sockfd, buf, sizeof(buf)) == -1) {
        perror("read");
        close(sockfd);
        return EXIT_FAILURE;
    }

    printf("Response to USER command: %s", buf);

    // Send the PASS command
    char pass_cmd[1024];
    snprintf(pass_cmd, sizeof(pass_cmd), POP3_PASS, password);
    if (send(sockfd, pass_cmd, strlen(pass_cmd), 0) == -1) {
        perror("send");
        close(sockfd);
        return EXIT_FAILURE;
    }

    // Read the response to the PASS command
    if (read(sockfd, buf, sizeof(buf)) == -1) {
        perror("read");
        close(sockfd);
        return EXIT_FAILURE;
    }

    printf("Response to PASS command: %s", buf);

    // Send the LIST command
    if (send(sockfd, POP3_LIST, strlen(POP3_LIST), 0) == -1) {
        perror("send");
        close(sockfd);
        return EXIT_FAILURE;
    }

    // Read the response to the LIST command
    int num_messages = 0;
    while (read(sockfd, buf, sizeof(buf)) > 0) {
        if (strstr(buf, "+OK")) {
            num_messages = atoi(buf + 4);
        } else if (strstr(buf, "-ERR")) {
            printf("Error retrieving message list: %s", buf);
        }
    }

    printf("Number of messages: %d\n", num_messages);

    // Send the RETR command for each message
    for (int i = 1; i <= num_messages; i++) {
        char retr_cmd[1024];
        snprintf(retr_cmd, sizeof(retr_cmd), POP3_RETR, i);
        if (send(sockfd, retr_cmd, strlen(retr_cmd), 0) == -1) {
            perror("send");
            close(sockfd);
            return EXIT_FAILURE;
        }

        // Read the response to the RETR command
        FILE *fp = fopen("message.txt", "w");
        while (read(sockfd, buf, sizeof(buf)) > 0) {
            if (strstr(buf, ".")) {
                break;
            }
            fprintf(fp, "%s", buf);
        }
        fclose(fp);

        // Send the DELE command for the message
        char dele_cmd[1024];
        snprintf(dele_cmd, sizeof(dele_cmd), POP3_DELE, i);
        if (send(sockfd, dele_cmd, strlen(dele_cmd), 0) == -1) {
            perror("send");
            close(sockfd);
            return EXIT_FAILURE;
        }

        // Read the response to the DELE command
        if (read(sockfd, buf, sizeof(buf)) == -1) {
            perror("read");
            close(sockfd);
            return EXIT_FAILURE;
        }

        printf("Response to DELE command: %s", buf);
    }

    // Send the RSET command
    if (send(sockfd, POP3_RSET, strlen(POP3_RSET), 0) == -1) {
        perror("send");
        close(sockfd);
        return EXIT_FAILURE;
    }

    // Read the response to the RSET command
    if (read(sockfd, buf, sizeof(buf)) == -1) {
        perror("read");
        close(sockfd);
        return EXIT_FAILURE;
    }

    printf("Response to RSET command: %s", buf);

    // Send the QUIT command
    if (send(sockfd, POP3_QUIT, strlen(POP3_QUIT), 0) == -1) {
        perror("send");
        close(sockfd);
        return EXIT_FAILURE;
    }

    // Close the socket
    close(sockfd);

    return EXIT_SUCCESS;
}