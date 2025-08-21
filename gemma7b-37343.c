//Gemma-7B DATASET v1.0 Category: System process viewer ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <sys/sysctl.h>

#define MAX_PROC_NAME_LEN 255

typedef struct PROC_INFO {
    char name[MAX_PROC_NAME_LEN];
    int pid;
    struct PROC_INFO *next;
} PROC_INFO;

PROC_INFO *proc_info_head = NULL;

void add_proc_info(char *name, int pid) {
    PROC_INFO *new_info = malloc(sizeof(PROC_INFO));
    new_info->name[0] = '\0';
    strncpy(new_info->name, name, MAX_PROC_NAME_LEN - 1);
    new_info->pid = pid;
    new_info->next = NULL;

    if (proc_info_head == NULL) {
        proc_info_head = new_info;
    } else {
        proc_info_head->next = new_info;
    }
}

void print_proc_info() {
    PROC_INFO *current_info = proc_info_head;
    while (current_info) {
        printf("%s (PID: %d)\n", current_info->name, current_info->pid);
        current_info = current_info->next;
    }
}

int main() {
    int k = 0;
    char name[MAX_PROC_NAME_LEN];
    int pid;

    while (1) {
        k++;
        printf("Enter process name: ");
        scanf("%s", name);

        if (strcmp(name, "quit") == 0) {
            break;
        }

        printf("Enter process PID: ");
        scanf("%d", &pid);

        add_proc_info(name, pid);
    }

    print_proc_info();

    return 0;
}