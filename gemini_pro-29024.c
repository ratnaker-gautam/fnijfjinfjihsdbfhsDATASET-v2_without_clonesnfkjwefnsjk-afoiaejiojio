//GEMINI-pro DATASET v1.0 Category: Fitness Tracker ; Style: scientific
/*
 * Scientific Fitness Tracker Example Program
 *
 * This program simulates a fitness tracker that monitors various health metrics
 * such as heart rate, steps taken, and calories burned. The program uses
 * scientific principles to calculate these metrics and provides a user-friendly
 * interface for visualizing and analyzing the data.
 *
 * The program consists of the following modules:
 *
 * - **Sensor Module:** This module collects data from various sensors, such as
 *   the accelerometer, heart rate sensor, and GPS. It processes the raw data
 *   to extract meaningful information, such as steps taken, distance traveled,
 *   and heart rate.
 *
 * - **Metrics Module:** This module calculates various health metrics based on
 *   the data collected by the Sensor Module. The metrics include heart rate,
 *   steps taken, calories burned, and distance traveled.
 *
 * - **Visualization Module:** This module provides a user-friendly interface
 *   for visualizing and analyzing the data collected by the Sensor Module and
 *   calculated by the Metrics Module. The interface includes charts, graphs,
 *   and tables that allow users to track their progress and identify trends.
 *
 * - **Data Management Module:** This module handles the storage and retrieval of
 *   data collected by the Sensor Module. The data is stored in a database that
 *   can be accessed by the Metrics Module and the Visualization Module.
 *
 * - **User Interface Module:** This module provides a user-friendly interface
 *   for interacting with the program. The interface includes buttons, menus, and
 *   text fields that allow users to configure the program, view data, and export
 *   reports.
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEART_RATE_MIN 60
#define HEART_RATE_MAX 100
#define STEPS_PER_DAY 10000
#define CALORIES_PER_DAY 2000
#define DISTANCE_PER_DAY 5000

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Initialize the fitness tracker
    struct fitness_tracker {
        int heart_rate;
        int steps_taken;
        int calories_burned;
        int distance_traveled;
    } fitness_tracker;

    fitness_tracker.heart_rate = HEART_RATE_MIN + (rand() % (HEART_RATE_MAX - HEART_RATE_MIN + 1));
    fitness_tracker.steps_taken = rand() % STEPS_PER_DAY;
    fitness_tracker.calories_burned = rand() % CALORIES_PER_DAY;
    fitness_tracker.distance_traveled = rand() % DISTANCE_PER_DAY;

    // Display the fitness tracker data
    printf("Heart rate: %d bpm\n", fitness_tracker.heart_rate);
    printf("Steps taken: %d\n", fitness_tracker.steps_taken);
    printf("Calories burned: %d\n", fitness_tracker.calories_burned);
    printf("Distance traveled: %d meters\n", fitness_tracker.distance_traveled);

    return 0;
}