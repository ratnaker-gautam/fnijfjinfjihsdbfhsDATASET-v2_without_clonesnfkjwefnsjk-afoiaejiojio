//Falcon-180B DATASET v1.0 Category: Appointment Scheduler ; Style: recursive
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

typedef struct appointment{
    char name[50];
    int date;
    int month;
    int year;
    int hour;
    int minute;
}appointment;

void addAppointment(appointment arr[], int size, int *next, int day, int month, int year, int hour, int minute, char name[50]){
    if(*next >= size){
        printf("Sorry! No more space to add appointments.\n");
        return;
    }
    strcpy(arr[*next].name,name);
    arr[*next].date = day;
    arr[*next].month = month;
    arr[*next].year = year;
    arr[*next].hour = hour;
    arr[*next].minute = minute;
    (*next)++;
}

void displayAppointments(appointment arr[], int size, int next){
    printf("Name\tDate(dd/mm/yyyy)\tTime(hh:mm)\n");
    for(int i=0;i<next;i++){
        printf("%s\t%d/%d/%d\t%d:%d\n",arr[i].name,arr[i].date,arr[i].month,arr[i].year,arr[i].hour,arr[i].minute);
    }
}

int main(){
    int size = 10;
    appointment arr[size];
    int next = 0;
    int choice,day,month,year,hour,minute;
    char name[50];

    srand(time(NULL));
    for(int i=0;i<size;i++){
        arr[i].date = rand()%28 + 1;
        arr[i].month = rand()%12 + 1;
        arr[i].year = rand()%100 + 1900;
        arr[i].hour = rand()%24;
        arr[i].minute = rand()%60;
    }

    while(1){
        printf("\n1.Add Appointment\n2.Display Appointments\n3.Exit\n");
        scanf("%d",&choice);
        switch(choice){
            case 1:
                printf("Enter name: ");
                scanf("%s",name);
                printf("Enter day(1-28): ");
                scanf("%d",&day);
                printf("Enter month(1-12): ");
                scanf("%d",&month);
                printf("Enter year(1900-2099): ");
                scanf("%d",&year);
                printf("Enter time(hh:mm): ");
                scanf("%d:%d",&hour,&minute);
                addAppointment(arr,size,&next,day,month,year,hour,minute,name);
                break;
            case 2:
                displayAppointments(arr,size,next);
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid choice!\n");
        }
    }
    return 0;
}