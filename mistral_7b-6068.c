//MISTRAL-7B DATASET v1.0 Category: Sorting ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

#define MAX_SIZE 100

typedef struct {
    int id;
    char name[50];
} Student;

void bubbleSort(Student arr[], int n) {
    int i, j, tempID, tempStrLen;
    char tempName[50];

    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (arr[j].id > arr[j + 1].id) {
                tempID = arr[j].id;
                arr[j].id = arr[j + 1].id;
                arr[j + 1].id = tempID;

                tempStrLen = strlen(arr[j].name);
                strncpy(tempName, arr[j + 1].name, MAX_SIZE);
                strncpy(arr[j + 1].name, arr[j].name, MAX_SIZE);
                strncpy(arr[j].name, tempName, MAX_SIZE);
            }
        }
    }
}

void printStudent(Student student) {
    printf("%d %s\n", student.id, student.name);
}

int main() {
    int fd;
    Student students[MAX_SIZE];
    int i, n;

    fd = open("students.txt", O_RDONLY);
    if (fd < 0) {
        perror("Error opening file");
        return 1;
    }

    n = read(fd, students, sizeof(Student) * MAX_SIZE);
    if (n < 0) {
        perror("Error reading file");
        return 1;
    }

    close(fd);

    bubbleSort(students, n);

    printf("Sorted Students:\n");
    for (i = 0; i < n; i++) {
        printStudent(students[i]);
    }

    return 0;
}