//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>

#define SIZE 1024

typedef struct {
    int id;
    char name[20];
    int size;
    int* data;
    struct process* next;
} process;

process* head = NULL;

void add_process(int id, char* name, int size) {
    process* temp = (process*)malloc(sizeof(process));
    if (temp == NULL) {
        printf("Error: Memory allocation failed!\n");
        exit(1);
    }
    temp->id = id;
    strcpy(temp->name, name);
    temp->size = size;
    temp->data = (int*)malloc(size * SIZE);
    if (temp->data == NULL) {
        printf("Error: Memory allocation failed!\n");
        exit(1);
    }
    temp->next = NULL;
    if (head == NULL) {
        head = temp;
    } else {
        process* p = head;
        while (p->next!= NULL) {
            p = p->next;
        }
        p->next = temp;
    }
}

void remove_process(int id) {
    process* p = head;
    while (p!= NULL && p->id!= id) {
        p = p->next;
    }
    if (p == NULL) {
        printf("Error: Process not found!\n");
    } else {
        free(p->data);
        free(p);
        if (head == p) {
            head = p->next;
        } else {
            process* q = head;
            while (q->next!= p) {
                q = q->next;
            }
            q->next = p->next;
        }
    }
}

void display_processes() {
    process* p = head;
    printf("ID\tName\tSize\n");
    while (p!= NULL) {
        printf("%d\t%s\t%d\n", p->id, p->name, p->size);
        p = p->next;
    }
}

int main() {
    add_process(1, "Process 1", 100);
    add_process(2, "Process 2", 200);
    add_process(3, "Process 3", 300);
    display_processes();
    remove_process(2);
    display_processes();
    return 0;
}