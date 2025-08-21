//GPT-4o-mini DATASET v1.0 Category: Database Indexing System ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STUDENTS 100
#define NAME_LENGTH 50

typedef struct {
    int id;
    char name[NAME_LENGTH];
    float gpa;
} Student;

typedef struct {
    int index;
    float gpa;
} IndexEntry;

Student students[MAX_STUDENTS];
IndexEntry indexTable[MAX_STUDENTS];
int studentCount = 0;
int indexCount = 0;

void addStudent(int id, const char *name, float gpa) {
    if (studentCount < MAX_STUDENTS) {
        students[studentCount].id = id;
        strncpy(students[studentCount].name, name, NAME_LENGTH);
        students[studentCount].gpa = gpa;
        indexTable[indexCount].index = studentCount;
        indexTable[indexCount].gpa = gpa;
        studentCount++;
        indexCount++;
    } else {
        printf("Database is full, cannot add more students\n");
    }
}

void sortIndex() {
    for (int i = 0; i < indexCount - 1; i++) {
        for (int j = 0; j < indexCount - i - 1; j++) {
            if (indexTable[j].gpa > indexTable[j + 1].gpa) {
                IndexEntry temp = indexTable[j];
                indexTable[j] = indexTable[j + 1];
                indexTable[j + 1] = temp;
            }
        }
    }
}

int binarySearchByGPA(float gpa) {
    int left = 0;
    int right = indexCount - 1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (indexTable[mid].gpa == gpa) {
            return indexTable[mid].index;
        }
        if (indexTable[mid].gpa < gpa) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }
    return -1;
}

void printStudents() {
    for (int i = 0; i < studentCount; i++) {
        printf("ID: %d, Name: %s, GPA: %.2f\n", students[i].id, students[i].name, students[i].gpa);
    }
}

int main() {
    addStudent(1, "Alice Smith", 3.7);
    addStudent(2, "Bob Johnson", 2.8);
    addStudent(3, "Charlie Brown", 3.2);
    addStudent(4, "David Wilson", 3.8);
    addStudent(5, "Emily Davis", 3.9);
    
    sortIndex();
    
    printf("Students List:\n");
    printStudents();

    float searchGPA = 3.8;
    int resultIndex = binarySearchByGPA(searchGPA);
    
    if (resultIndex != -1) {
        printf("Student with GPA %.1f found: %s\n", searchGPA, students[resultIndex].name);
    } else {
        printf("No student found with GPA %.1f\n", searchGPA);
    }
    
    return 0;
}