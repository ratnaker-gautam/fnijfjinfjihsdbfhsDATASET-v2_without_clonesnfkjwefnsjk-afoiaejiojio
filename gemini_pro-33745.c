//GEMINI-pro DATASET v1.0 Category: Database simulation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>

// Database structure
typedef struct {
    int id;
    char *name;
    int age;
} Person;

// Database array
Person database[100];

// Semaphore to protect the database
sem_t database_lock;

// Thread function to insert a person into the database
void *insert_person(void *arg) {
    // Get the person to insert
    Person *person = (Person *)arg;

    // Acquire the database lock
    sem_wait(&database_lock);

    // Insert the person into the database
    database[person->id] = *person;

    // Release the database lock
    sem_post(&database_lock);

    return NULL;
}

// Thread function to delete a person from the database
void *delete_person(void *arg) {
    // Get the person to delete
    int id = *(int *)arg;

    // Acquire the database lock
    sem_wait(&database_lock);

    // Delete the person from the database
    database[id].id = -1;
    database[id].name = NULL;
    database[id].age = -1;

    // Release the database lock
    sem_post(&database_lock);

    return NULL;
}

// Thread function to update a person in the database
void *update_person(void *arg) {
    // Get the person to update
    Person *person = (Person *)arg;

    // Acquire the database lock
    sem_wait(&database_lock);

    // Update the person in the database
    database[person->id] = *person;

    // Release the database lock
    sem_post(&database_lock);

    return NULL;
}

// Thread function to read a person from the database
void *read_person(void *arg) {
    // Get the person to read
    int id = *(int *)arg;

    // Acquire the database lock
    sem_wait(&database_lock);

    // Read the person from the database
    Person person = database[id];

    // Release the database lock
    sem_post(&database_lock);

    // Print the person
    printf("ID: %d, Name: %s, Age: %d\n", person.id, person.name, person.age);

    return NULL;
}

int main() {
    // Initialize the database
    for (int i = 0; i < 100; i++) {
        database[i].id = -1;
        database[i].name = NULL;
        database[i].age = -1;
    }

    // Initialize the semaphore
    sem_init(&database_lock, 0, 1);

    // Create the threads
    pthread_t threads[100];
    for (int i = 0; i < 100; i++) {
        // Create a person
        Person person;
        person.id = i;
        person.name = malloc(10);
        sprintf(person.name, "Person %d", i);
        person.age = i;

        // Create a thread to insert the person into the database
        pthread_create(&threads[i], NULL, insert_person, &person);
    }

    // Join the threads
    for (int i = 0; i < 100; i++) {
        pthread_join(threads[i], NULL);
    }

    // Create the threads
    for (int i = 0; i < 100; i++) {
        // Create a random number
        int id = rand() % 100;

        // Create a thread to delete the person from the database
        pthread_create(&threads[i], NULL, delete_person, &id);
    }

    // Join the threads
    for (int i = 0; i < 100; i++) {
        pthread_join(threads[i], NULL);
    }

    // Create the threads
    for (int i = 0; i < 100; i++) {
        // Create a person
        Person person;
        person.id = i;
        person.name = malloc(10);
        sprintf(person.name, "Person %d", i);
        person.age = i;

        // Create a thread to update the person in the database
        pthread_create(&threads[i], NULL, update_person, &person);
    }

    // Join the threads
    for (int i = 0; i < 100; i++) {
        pthread_join(threads[i], NULL);
    }

    // Create the threads
    for (int i = 0; i < 100; i++) {
        // Create a random number
        int id = rand() % 100;

        // Create a thread to read the person from the database
        pthread_create(&threads[i], NULL, read_person, &id);
    }

    // Join the threads
    for (int i = 0; i < 100; i++) {
        pthread_join(threads[i], NULL);
    }

    // Destroy the semaphore
    sem_destroy(&database_lock);

    return 0;
}