//MISTRAL-7B DATASET v1.0 Category: Sorting ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX_SIZE 100000

typedef struct {
    int id;
    char name[50];
} Student;

void bubbleSort(Student arr[], int n) {
    int i, j, temp_id, temp_str_len, flag;
    char temp_str[100];

    for (i = 0; i < n - 1; i++) {
        flag = 0;
        for (j = 0; j < n - i - 1; j++) {
            if (arr[j].id > arr[j + 1].id) {
                temp_id = arr[j].id;
                arr[j].id = arr[j + 1].id;
                arr[j + 1].id = temp_id;

                strcpy(temp_str, arr[j].name);
                strncpy(arr[j].name, arr[j + 1].name, MAX_SIZE - 1);
                strncpy(arr[j + 1].name, temp_str, MAX_SIZE - 1);

                temp_str_len = strlen(arr[j].name);
                arr[j].name[temp_str_len] = '\0';
                arr[j + 1].name[temp_str_len] = '\0';

                flag = 1;
            }
        }
        if (flag == 0)
            break;
    }
}

int main() {
    Student students[MAX_SIZE];
    int n, i;

    printf("Enter number of students: ");
    scanf("%d", &n);

    printf("\nEnter student details:\n");
    for (i = 0; i < n; i++) {
        printf("\nID: ");
        scanf("%d", &students[i].id);

        printf("Name: ");
        scanf("%s", students[i].name);
        students[i].name[strlen(students[i].name)] = '\0';
    }

    bubbleSort(students, n);

    printf("\nSorted student details:\n");
    for (i = 0; i < n; i++) {
        printf("\nID: %d", students[i].id);
        printf("\nName: %s", students[i].name);
    }

    return 0;
}