//GPT-4o-mini DATASET v1.0 Category: Error handling ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void logError(const char *message, const char *file, int line) {
    FILE *logFile = fopen("error_log.txt", "a");
    if (logFile) {
        fprintf(logFile, "Error: %s | File: %s | Line: %d\n", message, file, line);
        fclose(logFile);
    } else {
        fprintf(stderr, "Error opening log file, logging to stderr instead\n");
        fprintf(stderr, "Error: %s | File: %s | Line: %d\n", message, file, line);
    }
}

#define ERR_LOG(msg) logError(msg, __FILE__, __LINE__)

typedef struct {
    char *name;
    int age;
} Person;

Person *createPerson(const char *name, int age) {
    if (age < 0) {
        ERR_LOG("Age cannot be negative");
        return NULL;
    }
    
    Person *newPerson = malloc(sizeof(Person));
    if (!newPerson) {
        ERR_LOG("Memory allocation failed for Person");
        return NULL;
    }
    
    newPerson->name = strdup(name);
    if (!newPerson->name) {
        ERR_LOG("Memory allocation failed for name");
        free(newPerson);
        return NULL;
    }
    
    newPerson->age = age;
    return newPerson;
}

void freePerson(Person *person) {
    if (person) {
        if (person->name) {
            free(person->name);
        }
        free(person);
    }
}

void displayPerson(const Person *person) {
    if (!person) {
        ERR_LOG("Cannot display a NULL person");
        return;
    }
    
    printf("Name: %s, Age: %d\n", person->name, person->age);
}

void safePrintAge(const Person *person) {
    if (!person) {
        ERR_LOG("Attempted to print age of a NULL person");
        return;
    }
    
    if (person->age >= 0) {
        printf("Age: %d\n", person->age);
    } else {
        ERR_LOG("Invalid age encountered during print");
    }
}

int main() {
    Person *alice = createPerson("Alice", 30);
    if (!alice) {
        return EXIT_FAILURE;
    }
    
    displayPerson(alice);
    safePrintAge(alice);
    
    Person *bob = createPerson("Bob", -5);  // This should trigger an error log
    if (!bob) {
        fprintf(stderr, "Alice created successfully, but Bob creation failed. Check logs.\n");
    }
    
    freePerson(alice);
    freePerson(bob);
    
    // Check if the log file has recorded the errors
    FILE *logFile = fopen("error_log.txt", "r");
    if (logFile) {
        char buffer[256];
        printf("Error Log Contents:\n");
        while (fgets(buffer, sizeof(buffer), logFile)) {
            printf("%s", buffer);
        }
        fclose(logFile);
    } else {
        fprintf(stderr, "Failed to open error log for reading.\n");
    }
    
    return EXIT_SUCCESS;
}