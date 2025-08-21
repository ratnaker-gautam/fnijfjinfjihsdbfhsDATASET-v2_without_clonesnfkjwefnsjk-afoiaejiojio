//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: portable
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

#define N 10 //number of cities
#define D 5 //number of days

//structure for city
struct city{
    char name[20];
    int temp[D]; //array to store temperature for 5 days
    int humidity[D]; //array to store humidity for 5 days
};

//function to generate random temperature and humidity values
void random_weather(struct city *cities, int num_cities){
    srand(time(NULL));
    for(int i=0;i<num_cities;i++){
        for(int j=0;j<D;j++){
            cities[i].temp[j] = rand()%30 + 1; //generate random temperature between 1 and 30
            cities[i].humidity[j] = rand()%100; //generate random humidity between 0 and 99
        }
    }
}

//function to print weather report for a city
void print_weather(struct city *cities, int num_cities, int city_num){
    printf("\nWeather report for %s:\n", cities[city_num].name);
    for(int i=0;i<D;i++){
        printf("Day %d: Temperature - %d degrees Celsius, Humidity - %d%%\n", i+1, cities[city_num].temp[i], cities[city_num].humidity[i]);
    }
}

//function to print weather report for all cities
void print_all_weather(struct city *cities, int num_cities){
    for(int i=0;i<num_cities;i++){
        print_weather(cities, num_cities, i);
    }
}

int main(){
    struct city cities[N];
    int num_cities = N;

    //initialize city names
    for(int i=0;i<num_cities;i++){
        strcpy(cities[i].name, "City ");
        cities[i].name[5] = 'A' + i;
    }

    //generate random weather for 5 days
    random_weather(cities, num_cities);

    //print weather report for all cities
    printf("\nWeather report for %d cities:\n", num_cities);
    print_all_weather(cities, num_cities);

    return 0;
}