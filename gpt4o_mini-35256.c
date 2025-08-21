//GPT-4o-mini DATASET v1.0 Category: Database simulation ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 100
#define NAME_LENGTH 50

typedef struct {
    int id;
    char name[NAME_LENGTH];
    float score;
} Student;

typedef struct {
    Student records[MAX_RECORDS];
    int count;
} Database;

void initializeDatabase(Database *db) {
    db->count = 0;
}

void addStudent(Database *db, int id, const char *name, float score) {
    if (db->count < MAX_RECORDS) {
        db->records[db->count].id = id;
        strncpy(db->records[db->count].name, name, NAME_LENGTH - 1);
        db->records[db->count].name[NAME_LENGTH - 1] = '\0'; // Ensure null termination
        db->records[db->count].score = score;
        db->count++;
        printf("Added student ID %d: %s (Score: %.2f)\n", id, name, score);
    } else {
        printf("Database is full! Cannot add student.\n");
    }
}

void listStudents(const Database *db) {
    printf("\n--- Student Records ---\n");
    for (int i = 0; i < db->count; i++) {
        printf("ID: %d, Name: %s, Score: %.2f\n", db->records[i].id, db->records[i].name, db->records[i].score);
    }
    printf("-----------------------\n");
}

Student* findStudentById(const Database *db, int id) {
    for (int i = 0; i < db->count; i++) {
        if (db->records[i].id == id) {
            return &db->records[i];
        }
    }
    return NULL; // Not found
}

void updateStudentScore(Database *db, int id, float newScore) {
    Student *student = findStudentById(db, id);
    if (student) {
        student->score = newScore;
        printf("Updated student ID %d score to %.2f\n", id, newScore);
    } else {
        printf("Student with ID %d not found!\n", id);
    }
}

void deleteStudent(Database *db, int id) {
    for (int i = 0; i < db->count; i++) {
        if (db->records[i].id == id) {
            for (int j = i; j < db->count - 1; j++) {
                db->records[j] = db->records[j + 1]; // Shift records left
            }
            db->count--;
            printf("Deleted student ID %d\n", id);
            return;
        }
    }
    printf("Student with ID %d not found!\n", id);
}

void saveDatabaseToFile(const Database *db, const char *filename) {
    FILE *file = fopen(filename, "wb");
    if (!file) {
        printf("Error opening file for writing: %s\n", filename);
        return;
    }
    fwrite(db, sizeof(Database), 1, file);
    fclose(file);
    printf("Database saved to %s\n", filename);
}

void loadDatabaseFromFile(Database *db, const char *filename) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        printf("Error opening file for reading: %s\n", filename);
        return;
    }
    fread(db, sizeof(Database), 1, file);
    fclose(file);
    printf("Database loaded from %s\n", filename);
}

void freeDatabase(Database *db) {
    // In this simple simulation, there is no dynamic memory allocation, 
    // but a place to clean up if needed in a broader context.
    printf("Freeing database resources.\n");
}

int main() {
    Database db;
    initializeDatabase(&db);

    // Example Usage
    addStudent(&db, 1, "Alice", 85.5);
    addStudent(&db, 2, "Bob", 90.0);
    addStudent(&db, 3, "Charlie", 78.0);

    listStudents(&db);

    updateStudentScore(&db, 2, 95.0);
    listStudents(&db);

    deleteStudent(&db, 1);
    listStudents(&db);

    saveDatabaseToFile(&db, "students.db");
    initializeDatabase(&db); // Clear current instance
    loadDatabaseFromFile(&db, "students.db");
    listStudents(&db);

    freeDatabase(&db);
    return 0;
}