//GEMINI-pro DATASET v1.0 Category: Resume Parsing System ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>

// Data structures
typedef struct resume {
    char *name;
    char *email;
    char *phone;
    char *skills;
    char *experience;
} Resume;

// Thread function
void *parse_resume(void *args) {
    // Get the resume argument
    Resume *resume = (Resume *)args;

    // Parse the resume data
    char *name = strtok(resume->name, " ");
    char *email = strtok(resume->email, "@");
    char *phone = strtok(resume->phone, "-");
    char *skills = strtok(resume->skills, ",");
    char *experience = strtok(resume->experience, "\n");

    // Print the parsed data
    printf("Name: %s\n", name);
    printf("Email: %s\n", email);
    printf("Phone: %s\n", phone);
    printf("Skills: %s\n", skills);
    printf("Experience: %s\n", experience);

    // Free the resume data
    free(resume->name);
    free(resume->email);
    free(resume->phone);
    free(resume->skills);
    free(resume->experience);
    free(resume);

    // Return NULL to indicate successful execution
    return NULL;
}

// Main program
int main() {
    // Create a thread pool
    pthread_t threads[10];

    // Create a resume for each thread
    Resume resumes[10];
    for (int i = 0; i < 10; i++) {
        resumes[i].name = (char *)malloc(100);
        resumes[i].email = (char *)malloc(100);
        resumes[i].phone = (char *)malloc(100);
        resumes[i].skills = (char *)malloc(100);
        resumes[i].experience = (char *)malloc(100);

        sprintf(resumes[i].name, "John Doe %d", i);
        sprintf(resumes[i].email, "johndoe%d@example.com", i);
        sprintf(resumes[i].phone, "555-555-555%d", i);
        sprintf(resumes[i].skills, "C, Python, Java", i);
        sprintf(resumes[i].experience, "10 years of experience in software development", i);
    }

    // Create the threads
    for (int i = 0; i < 10; i++) {
        pthread_create(&threads[i], NULL, parse_resume, (void *)&resumes[i]);
    }

    // Join the threads
    for (int i = 0; i < 10; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}