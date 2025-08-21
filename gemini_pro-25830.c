//GEMINI-pro DATASET v1.0 Category: Building a IMAP Client ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>

int main()
{
    // Let's be honest, who uses IMAP nowadays?
    // But hey, it's still fun to write code for it, right?

    // Let's start with creating a socket.
    // We're going to use the trusty old TCP protocol.
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Now let's connect to the IMAP server.
    // We'll use the good old localhost as our server.
    struct sockaddr_in servaddr;
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = inet_addr("127.0.0.1");
    servaddr.sin_port = htons(143);

    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("connect");
        return EXIT_FAILURE;
    }

    // Alright, we're connected to the server.
    // Let's say hello and see what it says back.
    char buf[1024];
    memset(buf, 0, sizeof(buf));
    recv(sockfd, buf, sizeof(buf), 0);
    printf("%s", buf);

    // Now let's send a CAPABILITY command to the server.
    // We want to know what capabilities it supports.
    const char *capability = "CAPABILITY\r\n";
    send(sockfd, capability, strlen(capability), 0);

    // Let's receive the response from the server.
    // Hopefully it will tell us what capabilities it supports.
    memset(buf, 0, sizeof(buf));
    recv(sockfd, buf, sizeof(buf), 0);
    printf("%s", buf);

    // Okay, the server has told us its capabilities.
    // Let's see if it supports the IMAP4rev1 capability.
    if (strstr(buf, "IMAP4rev1") != NULL) {
        printf("The server supports IMAP4rev1. That's good news!\n");
    } else {
        printf("The server does not support IMAP4rev1. That's a bummer.\n");
    }

    // Now let's try to login to the server.
    // Let's use the good old username and password.
    const char *username = "username";
    const char *password = "password";

    char login[strlen(username) + strlen(password) + 100];
    sprintf(login, "LOGIN %s %s\r\n", username, password);

    send(sockfd, login, strlen(login), 0);

    // Let's receive the response from the server.
    // Hopefully it will tell us that we're logged in.
    memset(buf, 0, sizeof(buf));
    recv(sockfd, buf, sizeof(buf), 0);
    printf("%s", buf);

    // Okay, we're logged in.
    // Let's try to list the messages in our inbox.
    const char *list = "LIST \"\" *\r\n";
    send(sockfd, list, strlen(list), 0);

    // Let's receive the response from the server.
    // Hopefully it will give us a list of messages.
    memset(buf, 0, sizeof(buf));
    recv(sockfd, buf, sizeof(buf), 0);
    printf("%s", buf);

    // Okay, we've got a list of messages.
    // Let's try to read the first message.
    const char *fetch = "FETCH 1 BODY[TEXT]\r\n";
    send(sockfd, fetch, strlen(fetch), 0);

    // Let's receive the response from the server.
    // Hopefully it will give us the body of the message.
    memset(buf, 0, sizeof(buf));
    recv(sockfd, buf, sizeof(buf), 0);
    printf("%s", buf);

    // Okay, we've read the message.
    // Let's try to logout of the server.
    const char *logout = "LOGOUT\r\n";
    send(sockfd, logout, strlen(logout), 0);

    // Let's receive the response from the server.
    // Hopefully it will tell us that we're logged out.
    memset(buf, 0, sizeof(buf));
    recv(sockfd, buf, sizeof(buf), 0);
    printf("%s", buf);

    // Okay, we're logged out.
    // Let's close the socket and go home.
    close(sockfd);

    return EXIT_SUCCESS;
}