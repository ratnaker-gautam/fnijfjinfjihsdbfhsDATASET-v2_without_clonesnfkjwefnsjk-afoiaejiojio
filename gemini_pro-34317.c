//GEMINI-pro DATASET v1.0 Category: Internet Speed Test Application ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    // Let's get this party started!
    printf("Prepare yourself for the ride of your life! We're about to test the speed of the internet like a rocket 🚀\n");

    // First, let's grab the timestamp. We'll use this to calculate how long the whole process takes.
    time_t start_time = time(NULL);

    // Next, we'll create a socket. Think of it like a special door that allows our computer to talk to others on the internet.
    int socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_fd == -1) {
        // Oh no, we hit a snag! The socket didn't open. Let's tell the user.
        perror("Failed to create socket");
        return EXIT_FAILURE;
    }

    // Now, let's fill in all the details about where we want to go. We'll use a website called speedtest.net that has kindly offered to help us measure our internet speed.
    struct sockaddr_in server_address;
    memset(&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(80); // The port number is like the door number of the building we want to visit. For speedtest.net, it's 80.
    if (inet_pton(AF_INET, "www.speedtest.net", &server_address.sin_addr) != 1) {
        // Uh-oh, we couldn't find the address of speedtest.net. Let's tell the user.
        perror("Failed to resolve speedtest.net");
        close(socket_fd); // Don't forget to close the socket before we exit!
        return EXIT_FAILURE;
    }

    // It's time to connect to speedtest.net!
    if (connect(socket_fd, (struct sockaddr*)&server_address, sizeof(server_address)) == -1) {
        // Darn it! We couldn't connect to the server. Let's tell the user.
        perror("Failed to connect to speedtest.net");
        close(socket_fd); // Don't forget to close the socket before we exit!
        return EXIT_FAILURE;
    }

    // Okay, we're connected! Let's send a special message to the server asking it to give us a test.
    const char* request = "GET /speedtest/upload.php HTTP/1.1\r\nHost: www.speedtest.net\r\nConnection: close\r\n\r\n";
    if (send(socket_fd, request, strlen(request), 0) == -1) {
        // Oops, we couldn't send the request. Let's tell the user.
        perror("Failed to send request to speedtest.net");
        close(socket_fd); // Don't forget to close the socket before we exit!
        return EXIT_FAILURE;
    }

    // Now, let's wait for the server's response.
    char buffer[1024];
    int bytes_received = recv(socket_fd, buffer, sizeof(buffer), 0);
    if (bytes_received == -1) {
        // Rats! We couldn't receive the response. Let's tell the user.
        perror("Failed to receive response from speedtest.net");
        close(socket_fd); // Don't forget to close the socket before we exit!
        return EXIT_FAILURE;
    }

    // Yay! We got the response! Let's find the part that tells us the upload speed.
    const char* speed_start = strstr(buffer, "Speed:");
    if (speed_start == NULL) {
        // Hmm, we couldn't find the speed in the response. Let's tell the user.
        printf("Failed to find speed in response from speedtest.net\n");
        close(socket_fd); // Don't forget to close the socket before we exit!
        return EXIT_FAILURE;
    }
    const char* speed_end = strstr(speed_start, "Mbps");
    if (speed_end == NULL) {
        // Darn it, we couldn't find the end of the speed in the response. Let's tell the user.
        printf("Failed to find end of speed in response from speedtest.net\n");
        close(socket_fd); // Don't forget to close the socket before we exit!
        return EXIT_FAILURE;
    }
    int speed = atoi(speed_start + 6);

    // We did it! We got the upload speed. Let's tell the user the good news.
    printf("Your upload speed is: %d Mbps\n", speed);

    // Now, let's close the socket and free up some resources.
    close(socket_fd);

    // Finally, let's calculate how long the whole test took.
    time_t end_time = time(NULL);
    double elapsed_time = difftime(end_time, start_time);

    // And let's tell the user the elapsed time, just for fun.
    printf("The test took: %.2f seconds\n", elapsed_time);

    // And that's it! We've successfully tested the internet speed. Now, go forth and enjoy your blazing-fast internet connection!
    return EXIT_SUCCESS;
}