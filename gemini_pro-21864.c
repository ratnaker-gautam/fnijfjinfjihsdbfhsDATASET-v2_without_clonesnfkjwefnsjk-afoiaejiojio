//GEMINI-pro DATASET v1.0 Category: Greedy Algorithms ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <limits.h>
#include <math.h>

// A simple greedy algorithm to find the minimum number of coins needed to make change for a given amount of money.
int min_coins(int amount) {
    int coins[] = { 1, 5, 10, 25 };
    int num_coins = 0;
    for (int i = 3; i >= 0; i--) {
        while (amount >= coins[i]) {
            amount -= coins[i];
            num_coins++;
        }
    }
    return num_coins;
}

// A simple greedy algorithm to find the maximum number of segments that can be cut from a rod of given length.
int max_segments(int length, int segment_lengths[]) {
    int num_segments = 0;
    while (length > 0) {
        int max_segment_length = 0;
        for (int i = 0; i < sizeof(segment_lengths) / sizeof(segment_lengths[0]); i++) {
            if (segment_lengths[i] <= length && segment_lengths[i] > max_segment_length) {
                max_segment_length = segment_lengths[i];
            }
        }
        length -= max_segment_length;
        num_segments++;
    }
    return num_segments;
}

// A simple greedy algorithm to find the maximum profit that can be obtained by buying and selling stocks.
int max_profit(int prices[]) {
    int profit = 0;
    int min_price = INT_MAX;
    for (int i = 0; i < sizeof(prices) / sizeof(prices[0]); i++) {
        if (prices[i] < min_price) {
            min_price = prices[i];
        } else if (prices[i] - min_price > profit) {
            profit = prices[i] - min_price;
        }
    }
    return profit;
}

// A simple greedy algorithm to find the minimum number of intervals needed to cover a given set of intervals.
int min_intervals(int intervals[][2]) {
    int num_intervals = 0;
    int last_interval_end = INT_MIN;
    for (int i = 0; i < sizeof(intervals) / sizeof(intervals[0]); i++) {
        if (intervals[i][0] > last_interval_end) {
            last_interval_end = intervals[i][1];
            num_intervals++;
        }
    }
    return num_intervals;
}

// A simple greedy algorithm to find the maximum number of tasks that can be scheduled on a given set of processors.
int max_tasks(int tasks[], int processors) {
    int num_tasks = 0;
    while (processors > 0 && sizeof(tasks) / sizeof(tasks[0]) > 0) {
        int min_task = INT_MAX;
        int min_task_index = -1;
        for (int i = 0; i < sizeof(tasks) / sizeof(tasks[0]); i++) {
            if (tasks[i] < min_task) {
                min_task = tasks[i];
                min_task_index = i;
            }
        }
        processors--;
        num_tasks++;
        tasks = tasks + min_task_index + 1;
    }
    return num_tasks;
}

int main() {
    int amount = 100;
    printf("Minimum number of coins needed to make change for %d: %d\n", amount, min_coins(amount));

    int length = 100;
    int segment_lengths[] = { 1, 5, 10, 25 };
    printf("Maximum number of segments that can be cut from a rod of length %d: %d\n", length, max_segments(length, segment_lengths));

    int prices[] = { 7, 1, 5, 3, 6, 4 };
    printf("Maximum profit that can be obtained by buying and selling stocks: %d\n", max_profit(prices));

    int intervals[][2] = { { 1, 3 }, { 2, 4 }, { 5, 7 }, { 6, 8 }, { 9, 11 } };
    printf("Minimum number of intervals needed to cover a given set of intervals: %d\n", min_intervals(intervals));

    int tasks[] = { 1, 2, 3, 4, 5 };
    int processors = 2;
    printf("Maximum number of tasks that can be scheduled on a given set of processors: %d\n", max_tasks(tasks, processors));

    return 0;
}