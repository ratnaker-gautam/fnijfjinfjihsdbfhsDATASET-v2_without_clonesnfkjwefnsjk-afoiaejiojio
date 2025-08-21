//GEMINI-pro DATASET v1.0 Category: Online Examination System ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Structure to store the details of a student
typedef struct {
    int id;
    char name[50];
    int score;
} student_t;

// Array to store the students
student_t students[10];

// Mutex to protect the students array
pthread_mutex_t students_mutex;

// Function to initialize the students array
void init_students() {
    for (int i = 0; i < 10; i++) {
        students[i].id = i + 1;
        sprintf(students[i].name, "Student %d", i + 1);
        students[i].score = 0;
    }
}

// Function to get the student by id
student_t* get_student(int id) {
    // Lock the students array
    pthread_mutex_lock(&students_mutex);

    // Find the student by id
    for (int i = 0; i < 10; i++) {
        if (students[i].id == id) {
            // Unlock the students array
            pthread_mutex_unlock(&students_mutex);

            return &students[i];
        }
    }

    // Unlock the students array
    pthread_mutex_unlock(&students_mutex);

    return NULL;
}

// Function to update the student's score
void update_score(int id, int score) {
    // Lock the students array
    pthread_mutex_lock(&students_mutex);

    // Find the student by id
    for (int i = 0; i < 10; i++) {
        if (students[i].id == id) {
            students[i].score = score;

            // Unlock the students array
            pthread_mutex_unlock(&students_mutex);

            return;
        }
    }

    // Unlock the students array
    pthread_mutex_unlock(&students_mutex);
}

// Function to print the students array
void print_students() {
    // Lock the students array
    pthread_mutex_lock(&students_mutex);

    // Print the students
    for (int i = 0; i < 10; i++) {
        printf("Student %d: %s, Score: %d\n", students[i].id, students[i].name, students[i].score);
    }

    // Unlock the students array
    pthread_mutex_unlock(&students_mutex);
}

// Thread function to update the score of a student
void* update_score_thread(void* arg) {
    // Get the student id and score from the argument
    int id = *(int*)arg;
    int score = *(int*)arg + 1;

    // Update the student's score
    update_score(id, score);

    return NULL;
}

int main() {
    // Initialize the students array
    init_students();

    // Create 10 threads to update the scores of the students
    pthread_t threads[10];
    for (int i = 0; i < 10; i++) {
        pthread_create(&threads[i], NULL, update_score_thread, (void*)&students[i].id);
    }

    // Join the threads
    for (int i = 0; i < 10; i++) {
        pthread_join(threads[i], NULL);
    }

    // Print the students array
    print_students();

    return 0;
}