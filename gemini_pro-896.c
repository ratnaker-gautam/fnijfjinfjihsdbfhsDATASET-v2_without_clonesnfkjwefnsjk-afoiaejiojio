//GEMINI-pro DATASET v1.0 Category: Building a IMAP Client ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>

#define IMAP_PORT 143

int main(int argc, char *argv[]) {
    if (argc < 3) {
        fprintf(stderr, "Usage: %s <hostname> <username> <password>\n", argv[0]);
        return 1;
    }

    int sockfd;
    struct sockaddr_in server_addr;

    /* Create a socket. */
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        return 1;
    }

    /* Set up the server address. */
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(IMAP_PORT);
    if (inet_pton(AF_INET, argv[1], &server_addr.sin_addr) <= 0) {
        perror("inet_pton");
        return 1;
    }

    /* Connect to the server. */
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect");
        return 1;
    }

    /* Send the greeting message. */
    char buf[1024];
    sprintf(buf, "A01 CAPABILITY\r\n");
    if (send(sockfd, buf, strlen(buf), 0) < 0) {
        perror("send");
        return 1;
    }

    /* Receive the server's response. */
    memset(buf, 0, sizeof(buf));
    if (recv(sockfd, buf, sizeof(buf), 0) < 0) {
        perror("recv");
        return 1;
    }

    /* Check if the server supports the IMAP protocol. */
    if (strstr(buf, "IMAP4") == NULL) {
        fprintf(stderr, "Server does not support IMAP.\n");
        return 1;
    }

    /* Send the login command. */
    sprintf(buf, "A01 LOGIN %s %s\r\n", argv[2], argv[3]);
    if (send(sockfd, buf, strlen(buf), 0) < 0) {
        perror("send");
        return 1;
    }

    /* Receive the server's response. */
    memset(buf, 0, sizeof(buf));
    if (recv(sockfd, buf, sizeof(buf), 0) < 0) {
        perror("recv");
        return 1;
    }

    /* Check if the login was successful. */
    if (strstr(buf, "OK") == NULL) {
        fprintf(stderr, "Login failed.\n");
        return 1;
    }

    /* Send the list command. */
    sprintf(buf, "A01 LIST \"\" *\r\n");
    if (send(sockfd, buf, strlen(buf), 0) < 0) {
        perror("send");
        return 1;
    }

    /* Receive the server's response. */
    memset(buf, 0, sizeof(buf));
    if (recv(sockfd, buf, sizeof(buf), 0) < 0) {
        perror("recv");
        return 1;
    }

    /* Parse the response and print the list of mailboxes. */
    char *mailbox_list = strstr(buf, "* LIST");
    if (mailbox_list != NULL) {
        char *mailbox_name;
        while ((mailbox_name = strtok(mailbox_list, " ")) != NULL) {
            printf("%s\n", mailbox_name);
            mailbox_list = NULL;
        }
    }

    /* Send the logout command. */
    sprintf(buf, "A01 LOGOUT\r\n");
    if (send(sockfd, buf, strlen(buf), 0) < 0) {
        perror("send");
        return 1;
    }

    /* Close the socket. */
    close(sockfd);

    return 0;
}