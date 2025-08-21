//Gemma-7B DATASET v1.0 Category: Socket programming ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <unistd.h>

int main()
{
    int sockfd, newsockfd, portno = 8888, yes_no = 0, count = 0;
    char buffer[1024], message[1024] = "Wanna chat with me? :D";

    // Socket setup
    sockfd = socket(AF_INET, SOCK_STREAM, htons(portno));
    if (sockfd < 0)
    {
        perror("Socket error");
        exit(1);
    }

    // Listening for connections
    listen(sockfd, 5);

    // Accepting connections
    newsockfd = accept(sockfd, NULL, NULL);
    if (newsockfd < 0)
    {
        perror("Accept error");
        exit(1);
    }

    // Sending the message
    send(newsockfd, message, sizeof(message), 0);

    // Receiving the answer
    recv(newsockfd, buffer, sizeof(buffer), 0);

    // Checking if the answer is yes
    if (strcmp(buffer, "Yes") == 0)
    {
        yes_no = 1;
    }

    // Counting the number of messages
    count++;

    // Sending a confirmation
    sprintf(message, "You said %s, and I received it! (Message %d)", buffer, count);
    send(newsockfd, message, sizeof(message), 0);

    // Closing connections
    close(newsockfd);
    close(sockfd);

    return 0;
}