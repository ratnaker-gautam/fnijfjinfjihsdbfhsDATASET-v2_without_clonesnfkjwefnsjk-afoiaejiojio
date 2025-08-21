//Falcon-180B DATASET v1.0 Category: Time Travel Simulator ; Style: Dennis Ritchie
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

//defining the size of the time machine
#define SIZE 100

//defining the structure for the time machine
struct timeMachine{
    int year;
    int month;
    int day;
    int hour;
    int minute;
    int second;
};

//defining the function prototypes
void createTimeMachine(struct timeMachine *machine);
void setTime(struct timeMachine *machine, int year, int month, int day, int hour, int minute, int second);
void displayTime(struct timeMachine *machine);

//defining the main function
int main(){
    struct timeMachine machine;
    createTimeMachine(&machine);
    setTime(&machine, 2022, 9, 15, 12, 30, 0);
    displayTime(&machine);
    return 0;
}

//defining the function to create a new time machine
void createTimeMachine(struct timeMachine *machine){
    machine->year = 0;
    machine->month = 0;
    machine->day = 0;
    machine->hour = 0;
    machine->minute = 0;
    machine->second = 0;
}

//defining the function to set the time in the time machine
void setTime(struct timeMachine *machine, int year, int month, int day, int hour, int minute, int second){
    machine->year = year;
    machine->month = month;
    machine->day = day;
    machine->hour = hour;
    machine->minute = minute;
    machine->second = second;
}

//defining the function to display the current time in the time machine
void displayTime(struct timeMachine *machine){
    printf("The current time in the time machine is: ");
    printf("%d-%d-%d ", machine->year, machine->month, machine->day);
    printf("%d:%d:%d ", machine->hour, machine->minute, machine->second);
}