//GEMINI-pro DATASET v1.0 Category: Movie Rating System ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Node structure for the decentralized movie rating system
typedef struct Node {
    char *movieTitle;
    int rating;
    struct Node *next;
} Node;

// Global head pointer for the linked list
Node *head = NULL;

// Function to add a new movie to the system
void addMovie(char *movieTitle, int rating) {
    // Create a new node
    Node *newNode = (Node *)malloc(sizeof(Node));
    newNode->movieTitle = (char *)malloc(strlen(movieTitle) + 1);
    strcpy(newNode->movieTitle, movieTitle);
    newNode->rating = rating;
    newNode->next = NULL;

    // If the linked list is empty, set the head pointer to the new node
    if (head == NULL) {
        head = newNode;
    } else {
        // Otherwise, traverse the linked list until we reach the end
        Node *currentNode = head;
        while (currentNode->next != NULL) {
            currentNode = currentNode->next;
        }
        // Then, add the new node to the end of the linked list
        currentNode->next = newNode;
    }
}

// Function to get the average rating for a movie
double getAverageRating(char *movieTitle) {
    // Traverse the linked list and find the movie
    Node *currentNode = head;
    while (currentNode != NULL) {
        if (strcmp(currentNode->movieTitle, movieTitle) == 0) {
            // If the movie is found, return its average rating
            return (double)currentNode->rating;
        }
        currentNode = currentNode->next;
    }
    // If the movie is not found, return -1
    return -1;
}

// Function to print the ratings of all movies in the system
void printAllRatings() {
    // Traverse the linked list and print the ratings of each movie
    Node *currentNode = head;
    while (currentNode != NULL) {
        printf("%s: %d\n", currentNode->movieTitle, currentNode->rating);
        currentNode = currentNode->next;
    }
}

// Main function
int main() {
    // Add some movies to the system
    addMovie("The Shawshank Redemption", 9);
    addMovie("The Godfather", 9);
    addMovie("The Dark Knight", 9);
    addMovie("12 Angry Men", 9);
    addMovie("The Lord of the Rings: The Return of the King", 10);

    // Get the average rating for a specific movie
    double averageRating = getAverageRating("The Shawshank Redemption");
    printf("The average rating for The Shawshank Redemption is: %.1f\n", averageRating);

    // Print the ratings of all movies in the system
    printAllRatings();

    return 0;
}