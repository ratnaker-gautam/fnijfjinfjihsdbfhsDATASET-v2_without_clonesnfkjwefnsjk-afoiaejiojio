//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 10000

int main() {
    int i, j, k, n = 0, m = 0;
    float percent;
    char *process_name[MAX];
    struct {
        int id;
        char name[20];
        int size;
    } process[MAX];

    system("clear");
    printf("\n\n\t\t\t\t\tWELCOME TO RAM MONITOR\n");
    printf("\n\n\t\t\t\t\t");
    for (i = 0; i < 80; i++) {
        printf("*");
    }
    printf("\n\n");

    printf("\n\t\t\t\t\tEnter number of process (1-%d): ", MAX - 1);
    scanf("%d", &n);

    printf("\n\t\t\t\t\tEnter process id, name and size for %d process:\n", n);

    for (i = 0; i < n; i++) {
        printf("\n\n\t\t\t\t\tProcess %d Details\n", i + 1);
        printf("\n\t\t\t\t\tEnter process id: ");
        scanf("%d", &process[i].id);

        printf("\n\t\t\t\t\tEnter process name: ");
        scanf("%s", process[i].name);

        printf("\n\t\t\t\t\tEnter process size in MB: ");
        scanf("%d", &process[i].size);

        strcpy(process_name[process[i].id], process[i].name);
    }

    printf("\n\n\t\t\t\t\tRAM USAGE REPORT\n");
    printf("\n\n\t\t\t\t\t");
    for (i = 0; i < 80; i++) {
        printf("*");
    }
    printf("\n\n");

    printf("\t\t\t\t\tProcess ID\tProcess Name\tProcess Size (MB)\n");
    printf("\t\t\t\t\t----------------------------------------------------\n");

    for (i = 0; i < n; i++) {
        printf("\t\t\t\t\t%d\t\t%s\t\t%d\n", process[i].id, process_name[process[i].id], process[i].size);
    }

    printf("\n\n\t\t\t\t\tTOTAL RAM USAGE = %d MB", m);

    if (m >= 1024) {
        printf("\n\n\t\t\t\t\tWARNING: RAM USAGE EXCEEDED 1GB!");
    }

    return 0;
}