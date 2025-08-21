//Falcon2-11B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int num_processes = 5;
    int process_lengths[num_processes];
    int cpu_times[num_processes];
    int process_count = 0;
    int max_process_length = 0;
    int i;

    for (i = 0; i < num_processes; i++) {
        process_lengths[i] = rand() % 100 + 1;
        cpu_times[i] = rand() % process_lengths[i];
        printf("Process %d: Length = %d, CPU Time = %d\n", i+1, process_lengths[i], cpu_times[i]);
        if (process_lengths[i] > max_process_length) {
            max_process_length = process_lengths[i];
        }
        process_count++;
    }

    printf("Max Process Length: %d\n", max_process_length);

    srand(time(0));

    int process_lengths_sorted[num_processes];
    int cpu_times_sorted[num_processes];

    for (i = 0; i < num_processes; i++) {
        process_lengths_sorted[i] = rand() % 100 + 1;
        cpu_times_sorted[i] = rand() % process_lengths_sorted[i];
        printf("Process %d: Length = %d, CPU Time = %d\n", i+1, process_lengths_sorted[i], cpu_times_sorted[i]);
    }

    int process_count_sorted = 0;
    int max_process_length_sorted = 0;

    for (i = 0; i < num_processes; i++) {
        if (process_lengths_sorted[i] > max_process_length_sorted) {
            max_process_length_sorted = process_lengths_sorted[i];
        }
        process_count_sorted++;
    }

    printf("Max Process Length (sorted): %d\n", max_process_length_sorted);

    int process_lengths_unsorted[num_processes];
    int cpu_times_unsorted[num_processes];

    for (i = 0; i < num_processes; i++) {
        process_lengths_unsorted[i] = rand() % 100 + 1;
        cpu_times_unsorted[i] = rand() % process_lengths_unsorted[i];
        printf("Process %d: Length = %d, CPU Time = %d\n", i+1, process_lengths_unsorted[i], cpu_times_unsorted[i]);
    }

    int process_count_unsorted = 0;
    int max_process_length_unsorted = 0;

    for (i = 0; i < num_processes; i++) {
        if (process_lengths_unsorted[i] > max_process_length_unsorted) {
            max_process_length_unsorted = process_lengths_unsorted[i];
        }
        process_count_unsorted++;
    }

    printf("Max Process Length (unsorted): %d\n", max_process_length_unsorted);

    return 0;
}