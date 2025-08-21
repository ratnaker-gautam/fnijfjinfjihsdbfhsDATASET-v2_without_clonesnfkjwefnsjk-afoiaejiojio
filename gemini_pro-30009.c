//GEMINI-pro DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>

typedef struct proc {
	int pid;
	int arrival;
	int burst;
	int finish;
	int turn;
	int wait;
} proc;

int main() {
	int n, i, j, min, sum = 0;
	float avgwt = 0, avgta = 0;
	printf("Enter the number of processes: ");
	scanf("%d", &n);
	proc p[n];
	printf("Enter the arrival and burst times of the processes:\n");
	for (i = 0; i < n; i++) {
		printf("Process %d:\n", i + 1);
		scanf("%d %d", &p[i].arrival, &p[i].burst);
		p[i].pid = i + 1;
		sum += p[i].burst;
	}
	for (i = 0; i < n; i++) {
		min = i;
		for (j = i + 1; j < n; j++) {
			if (p[j].arrival < p[min].arrival)
				min = j;
		}
		proc temp = p[i];
		p[i] = p[min];
		p[min] = temp;
	}
	int t = 0;
	for (i = 0; i < n; i++) {
		if (t < p[i].arrival)
			t = p[i].arrival;
		p[i].finish = t + p[i].burst;
		p[i].turn = p[i].finish - p[i].arrival;
		p[i].wait = p[i].turn - p[i].burst;
		avgwt += p[i].wait;
		avgta += p[i].turn;
		t += p[i].burst;
	}
	printf("Process\tArrival\tBurst\tFinish\tTurnaround\tWaiting\n");
	for (i = 0; i < n; i++) {
		printf("%d\t\t%d\t%d\t%d\t%d\t%d\n", p[i].pid, p[i].arrival, p[i].burst, p[i].finish, p[i].turn, p[i].wait);
	}
	avgwt /= n;
	avgta /= n;
	printf("Average waiting time: %f\n", avgwt);
	printf("Average turnaround time: %f\n", avgta);
	return 0;
}