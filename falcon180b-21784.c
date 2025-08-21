//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <dirent.h>
#include <pthread.h>

typedef struct {
    char name[50];
    int pid;
    int state;
} process;

void *process_thread(void *param) {
    process *p = (process *)param;
    char path[100];
    sprintf(path, "/proc/%d/status", p->pid);
    FILE *file = fopen(path, "r");
    if (file == NULL) {
        p->state = 0;
        return;
    }
    char line[100];
    while (fgets(line, sizeof(line), file)!= NULL) {
        if (strstr(line, "State:")!= NULL) {
            char state[10];
            sscanf(line, "State: %s", state);
            p->state = atoi(state);
            break;
        }
    }
    fclose(file);
}

void display_processes() {
    DIR *dir;
    struct dirent *ent;
    if ((dir = opendir("/proc"))!= NULL) {
        while ((ent = readdir(dir))!= NULL) {
            if (ent->d_type == DT_DIR) {
                int pid = atoi(ent->d_name);
                process p;
                strcpy(p.name, ent->d_name);
                p.pid = pid;
                pthread_t thread_id;
                pthread_create(&thread_id, NULL, process_thread, (void *)&p);
            }
        }
        closedir(dir);
    }
}

int main() {
    display_processes();
    return 0;
}