//GPT-4o-mini DATASET v1.0 Category: System boot optimizer ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 5

typedef struct Process {
    char name[20];
    int priority;
} Process;

void printProcesses(Process processes[], int count) {
    printf("The court of processes:\n");
    for (int i = 0; i < count; i++) {
        printf("  Process %s with priority %d\n", processes[i].name, processes[i].priority);
    }
}

void sortProcessesByPriority(Process processes[], int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (processes[j].priority < processes[j + 1].priority) {
                // Swap processes
                Process temp = processes[j];
                processes[j] = processes[j + 1];
                processes[j + 1] = temp;
            }
        }
    }
}

char* declareDevotion(Process a, Process b) {
    if (a.priority > b.priority) {
        return "I shall cherish thee above all!";
    } else if (a.priority < b.priority) {
        return "Thou art ever so important!";
    } else {
        return "We stand equal in love and need.";
    }
}

int main() {
    Process processes[MAX_PROCESSES] = {
        {"Romeo", 3},
        {"Juliet", 5},
        {"Mercutio", 2},
        {"Benvolio", 1},
        {"Tybalt", 4}
    };

    int processCount = 5;

    printf("As the sun riseth upon fair Verona, let us initiate our boot optimization:\n");
    printProcesses(processes, processCount);

    sortProcessesByPriority(processes, processCount);

    printf("\nAfter a night of deliberation, the processes rise with nobler priorities:\n");
    printProcesses(processes, processCount);

    printf("\nAnd now, let us declare our devotion:\n");
    for (int i = 0; i < processCount - 1; i++) {
        printf("%s and %s proclaim: %s\n", processes[i].name, processes[i + 1].name, declareDevotion(processes[i], processes[i + 1]));
    }

    printf("\nThus, we have optimized the boot, like love conquering all.\n");
    return 0;
}