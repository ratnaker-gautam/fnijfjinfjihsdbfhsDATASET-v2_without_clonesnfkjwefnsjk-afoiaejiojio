//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT 8080

int main()
{
    int sockfd, newsockfd, valread;
    struct sockaddr_in serv_addr, cli_addr;
    socklen_t clilen;
    char buffer[1024];
    char *hello = "Hello from server";

    // 😱 Socket creation failure? No way! We're pros here!
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1)
    {
        perror("Socket creation failed");
        exit(1);
    }
    else
        printf("Socket created successfully! Hurray! 🎉\n");

    // 🤯 Setting up the server address. This is like a fancy invitation for clients to connect.
    serv_addr.sin_family = AF_INET; // This is the Internet Protocol version 4
    serv_addr.sin_addr.s_addr = INADDR_ANY; // Our server can accept connections from any IP address, just like a friendly host!
    serv_addr.sin_port = htons(PORT); // htons() converts the host's byte order (big-endian) to network byte order (little-endian), ensuring our server can communicate with clients of different architectures.

    // 😲 Binding the socket to the server address. It's like giving our server a permanent address so clients can find us easily.
    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) == -1)
    {
        perror("Bind failed");
        exit(1);
    }
    else
        printf("Socket bound successfully! Let the connections flow! 🧲\n");

    // 🤩 Time to listen for clients. It's like hosting a grand party and waiting for guests to arrive.
    if (listen(sockfd, 5) == -1)
    {
        perror("Listen failed");
        exit(1);
    }
    else
        printf("Listening for connections! 👂\n");

    // 🤯 Accept incoming connections. We're like a bouncer at a club, deciding who gets to join our party!
    clilen = sizeof(cli_addr);
    newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);
    if (newsockfd == -1)
    {
        perror("Accept failed");
        exit(1);
    }
    else
        printf("Connection accepted! 🤝\n");

    // 🤯 Send a welcome message to the connected client. It's like saying, "Welcome to my humble server, have a seat and let's chat!"
    valread = send(newsockfd, hello, strlen(hello), 0);
    if (valread == -1)
    {
        perror("Send failed");
        exit(1);
    }
    else
        printf("Message sent! 💌\n");

    // 🤯 Receive a message from the client. Let's see what they have to say.
    memset(buffer, 0, sizeof(buffer));
    valread = recv(newsockfd, buffer, 1024, 0);
    if (valread == -1)
    {
        perror("Receive failed");
        exit(1);
    }
    else if (valread == 0)
    {
        printf("Client disconnected. 😢\n");
    }
    else
    {
        printf("Message received from client: %s\n", buffer);
        // 🤯 Send back a response to the client. It's like a friendly chat, you know?
        char *response = "Thank you for connecting! 😊";
        valread = send(newsockfd, response, strlen(response), 0);
        if (valread == -1)
        {
            perror("Send failed");
            exit(1);
        }
        else
            printf("Response sent! 💬\n");
    }

    // 🤯 Close the socket and free up resources. Time to clean up our mess!
    close(sockfd);
    close(newsockfd);
    return 0;
}