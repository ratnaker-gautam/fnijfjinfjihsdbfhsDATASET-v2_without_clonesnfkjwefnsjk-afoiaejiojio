//GEMINI-pro DATASET v1.0 Category: Online Examination System ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <netdb.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <signal.h>

// Server address
#define SERVER_ADDR "127.0.0.1"
// Server port
#define SERVER_PORT 8080

// Socket descriptor
int sockfd;

// Question database
struct question {
    char question_text[1024];
    int num_choices;
    char choices[1024][1024];
    int correct_choice;
};

// Question database
struct question questions[] = {
    {
        "What is the capital of France?",
        4,
        {"Paris", "London", "Rome", "Madrid"},
        0
    },
    {
        "Who is the current president of the United States?",
        4,
        {"Joe Biden", "Donald Trump", "Barack Obama", "George W. Bush"},
        0
    },
    {
        "What is the square root of 144?",
        4,
        {"10", "12", "14", "16"},
        1
    }
};

// Number of questions in the database
int num_questions = sizeof(questions) / sizeof(struct question);

// Current question index
int current_question_index = 0;

// Client handler function
void client_handler(int clientfd) {
    // Send the current question to the client
    struct question question = questions[current_question_index];
    send(clientfd, &question, sizeof(struct question), 0);

    // Receive the client's answer
    int answer;
    recv(clientfd, &answer, sizeof(int), 0);

    // Check if the answer is correct
    int correct = (answer == question.correct_choice);

    // Send the result to the client
    send(clientfd, &correct, sizeof(int), 0);

    // Increment the current question index
    current_question_index++;

    // If all questions have been answered, close the connection
    if (current_question_index == num_questions) {
        close(clientfd);
    }
}

// Main function
int main() {
    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    // Check if the socket was created successfully
    if (sockfd == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Bind the socket to the server address and port
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(struct sockaddr_in));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    server_addr.sin_addr.s_addr = inet_addr(SERVER_ADDR);

    if (bind(sockfd, (struct sockaddr *) &server_addr, sizeof(struct sockaddr_in)) == -1) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    // Listen for connections on the socket
    if (listen(sockfd, 5) == -1) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    // Accept connections from clients and handle them in a loop
    while (1) {
        // Accept a new connection
        int clientfd = accept(sockfd, NULL, NULL);

        // Check if the connection was accepted successfully
        if (clientfd == -1) {
            perror("accept");
            continue;
        }

        // Handle the client in a separate thread
        int pid = fork();

        if (pid == 0) {
            // Close the server socket in the child process
            close(sockfd);

            // Handle the client
            client_handler(clientfd);

            // Close the client socket
            close(clientfd);

            exit(EXIT_SUCCESS);
        } else if (pid > 0) {
            // Close the client socket in the parent process
            close(clientfd);
        } else {
            // Fork failed
            perror("fork");
            exit(EXIT_FAILURE);
        }
    }

    // Close the server socket
    close(sockfd);

    return 0;
}