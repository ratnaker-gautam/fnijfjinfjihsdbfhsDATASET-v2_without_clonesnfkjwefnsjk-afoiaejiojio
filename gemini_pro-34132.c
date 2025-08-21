//GEMINI-pro DATASET v1.0 Category: Resume Parsing System ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Structure to store resume information
typedef struct resume {
    char *name;
    char *email;
    char *phone;
    char *skills;
    char *experience;
} resume_t;

// Mutex to protect shared data
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// Thread function to parse a resume
void *parse_resume(void *arg) {
    // Lock the mutex
    pthread_mutex_lock(&mutex);

    // Get the resume from the argument
    resume_t *resume = (resume_t *)arg;

    // Parse the resume
    printf("Parsing resume for %s\n", resume->name);

    // Unlock the mutex
    pthread_mutex_unlock(&mutex);

    return NULL;
}

int main() {
    // Create an array of resumes
    resume_t resumes[] = {
        {"John Doe", "john.doe@example.com", "555-123-4567", "C, C++, Java, Python", "Software Engineer"},
        {"Jane Smith", "jane.smith@example.com", "555-234-5678", "HTML, CSS, JavaScript, PHP", "Web Developer"},
        {"Bob Jones", "bob.jones@example.com", "555-345-6789", "SQL, NoSQL, Hadoop, Spark", "Data Scientist"}
    };

    // Create an array of threads
    pthread_t threads[sizeof(resumes) / sizeof(resume_t)];

    // Create a thread for each resume
    for (int i = 0; i < sizeof(resumes) / sizeof(resume_t); i++) {
        pthread_create(&threads[i], NULL, parse_resume, &resumes[i]);
    }

    // Join all the threads
    for (int i = 0; i < sizeof(resumes) / sizeof(resume_t); i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}