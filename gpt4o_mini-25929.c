//GPT-4o-mini DATASET v1.0 Category: Time Travel Simulator ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_EVENTS 100
#define TIME_PERIODS 5

typedef struct {
    char name[100];
    char description[256];
} Event;

typedef struct {
    int year;
    Event events[MAX_EVENTS];
    int eventCount;
} TimePeriod;

void initialize_time_periods(TimePeriod *timePeriods);
void display_time_periods(TimePeriod *timePeriods);
void travel_in_time(TimePeriod *timePeriods, int year);

int main() {
    TimePeriod timePeriods[TIME_PERIODS];
    initialize_time_periods(timePeriods);
    
    int yearChoice;
    while (1) {
        display_time_periods(timePeriods);
        printf("Select the year to travel to (or type -1 to exit): ");
        scanf("%d", &yearChoice);
        
        if (yearChoice == -1) {
            break;
        }
        
        travel_in_time(timePeriods, yearChoice);
    }

    printf("Thank you for using the Time Travel Simulator!\n");
    return 0;
}

void initialize_time_periods(TimePeriod *timePeriods) {
    timePeriods[0].year = 1000;
    timePeriods[0].eventCount = 2;
    strcpy(timePeriods[0].events[0].name, "Foundation of the First Universities");
    strcpy(timePeriods[0].events[0].description, "The University of Bologna is founded, becoming the first university in the world.");
    strcpy(timePeriods[0].events[1].name, "Viking Exploration");
    strcpy(timePeriods[0].events[1].description, "Vikings explore and settle parts of North America.");

    timePeriods[1].year = 1500;
    timePeriods[1].eventCount = 2;
    strcpy(timePeriods[1].events[0].name, "The Age of Exploration");
    strcpy(timePeriods[1].events[0].description, "European explorers start traveling to and colonizing the Americas.");
    strcpy(timePeriods[1].events[1].name, "Leonardo da Vinci's Masterpiece");
    strcpy(timePeriods[1].events[1].description, "Leonardo da Vinci begins painting the Mona Lisa.");

    timePeriods[2].year = 1900;
    timePeriods[2].eventCount = 2;
    strcpy(timePeriods[2].events[0].name, "Invention of the Automobile");
    strcpy(timePeriods[2].events[0].description, "Henry Ford introduces the assembly line for motor vehicles.");
    strcpy(timePeriods[2].events[1].name, "The First Flight");
    strcpy(timePeriods[2].events[1].description, "The Wright brothers successfully fly the first powered airplane.");

    timePeriods[3].year = 2000;
    timePeriods[3].eventCount = 2;
    strcpy(timePeriods[3].events[0].name, "The Rise of the Internet");
    strcpy(timePeriods[3].events[0].description, "The Internet becomes a dominant force in communication and business.");
    strcpy(timePeriods[3].events[1].name, "Human Genome Project");
    strcpy(timePeriods[3].events[1].description, "The Human Genome Project is completed, mapping the entire human genome.");

    timePeriods[4].year = 2050;
    timePeriods[4].eventCount = 2;
    strcpy(timePeriods[4].events[0].name, "Space Colonization Attempts");
    strcpy(timePeriods[4].events[0].description, "Mankind attempts to colonize Mars and establish bases on other planets.");
    strcpy(timePeriods[4].events[1].name, "Fusion Energy");
    strcpy(timePeriods[4].events[1].description, "Breakthroughs in fusion power lead to clean and sustainable energy.");
}

void display_time_periods(TimePeriod *timePeriods) {
    printf("\nAvailable Time Travel Destinations:\n");
    for (int i = 0; i < TIME_PERIODS; i++) {
        printf("Year: %d\n", timePeriods[i].year);
    }
}

void travel_in_time(TimePeriod *timePeriods, int year) {
    int found = 0;
    for (int i = 0; i < TIME_PERIODS; i++) {
        if (timePeriods[i].year == year) {
            found = 1;
            printf("\nTraveling to the year %d...\n", year);
            for (int j = 0; j < timePeriods[i].eventCount; j++) {
                printf("Event: %s\nDescription: %s\n", timePeriods[i].events[j].name, timePeriods[i].events[j].description);
            }
            break;
        }
    }
    if (!found) {
        printf("No time travel events recorded for the year %d.\n", year);
    }
}