//GEMINI-pro DATASET v1.0 Category: Networking ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>
#include <unistd.h>

int main(int argc, char *argv[]) {
    // Let's pretend we're a little penguin who wants to send a message to its friend.
    // First, we need to waddle over to the post office (socket).
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Oops! I tripped and fell on the way to the post office!");
        return EXIT_FAILURE;
    }

    // Now we need to find our friend's mailbox (server address).
    struct sockaddr_in servaddr;
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(8080);
    if (inet_pton(AF_INET, "127.0.0.1", &servaddr.sin_addr) <= 0) {
        perror("Uh-oh! I can't seem to find my friend's mailbox!");
        return EXIT_FAILURE;
    }

    // Time to deliver our message (connect to the server).
    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("Oops! I tried to go through the mailbox, but it's locked!");
        return EXIT_FAILURE;
    }

    // Now let's make our message fancy (create a buffer).
    char buf[1024];
    strcpy(buf, "Dear Friend,\n\nI hope this message finds you well. I'm just writing to say hello and wish you a fish-tastic day!\n\nYour friend,\nThe Little Penguin");

    // Finally, let's send our message (write to the socket).
    if (write(sockfd, buf, strlen(buf)) < 0) {
        perror("Oh no! I slipped on a fish bone and my message got lost!");
        return EXIT_FAILURE;
    }

    // Now let's patiently wait for a reply (read from the socket).
    char reply[1024];
    if (read(sockfd, reply, sizeof(reply)) < 0) {
        perror("Rats! I didn't get any mail today!");
        return EXIT_FAILURE;
    }

    // Yay! We got a reply (print it out).
    printf("My friend replied: %s\n", reply);

    // Don't forget to close the mailbox (close the socket).
    close(sockfd);

    return EXIT_SUCCESS;
}