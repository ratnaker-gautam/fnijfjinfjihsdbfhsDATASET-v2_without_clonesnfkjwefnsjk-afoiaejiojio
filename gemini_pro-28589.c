//GEMINI-pro DATASET v1.0 Category: Online Examination System ; Style: multi-threaded
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Structure to store the details of a question
typedef struct {
    char question[100];
    char options[4][50];
    char answer;
} Question;

// Structure to store the details of a student
typedef struct {
    char name[50];
    int score;
} Student;

// Array of questions
Question questions[] = {
    {"What is the capital of India?", {"Delhi", "Mumbai", "Chennai", "Kolkata"}, 'A'},
    {"Who is the Prime Minister of India?", {"Narendra Modi", "Rahul Gandhi", "Arvind Kejriwal", "Mamata Banerjee"}, 'A'},
    {"What is the national animal of India?", {"Tiger", "Lion", "Elephant", "Leopard"}, 'A'},
    {"What is the national bird of India?", {"Peacock", "Eagle", "Parrot", "Owl"}, 'A'},
    {"What is the national flower of India?", {"Lotus", "Rose", "Jasmine", "Marigold"}, 'A'}
};

// Array of students
Student students[] = {
    {"Student 1", 0},
    {"Student 2", 0},
    {"Student 3", 0},
    {"Student 4", 0},
    {"Student 5", 0}
};

// Mutex to protect the shared variables
pthread_mutex_t mutex;

// Function to calculate the score of a student
void *calculate_score(void *args) {
    // Get the student details
    Student *student = (Student *)args;

    // Lock the mutex
    pthread_mutex_lock(&mutex);

    // Calculate the score
    for (int i = 0; i < 5; i++) {
        if (student->name[i] == questions[i].answer) {
            student->score++;
        }
    }

    // Unlock the mutex
    pthread_mutex_unlock(&mutex);

    return NULL;
}

// Main function
int main() {
    // Initialize the mutex
    pthread_mutex_init(&mutex, NULL);

    // Create threads for each student
    pthread_t threads[5];
    for (int i = 0; i < 5; i++) {
        pthread_create(&threads[i], NULL, calculate_score, &students[i]);
    }

    // Wait for all threads to complete
    for (int i = 0; i < 5; i++) {
        pthread_join(threads[i], NULL);
    }

    // Print the results
    for (int i = 0; i < 5; i++) {
        printf("%s: %d\n", students[i].name, students[i].score);
    }

    // Destroy the mutex
    pthread_mutex_destroy(&mutex);

    return 0;
}