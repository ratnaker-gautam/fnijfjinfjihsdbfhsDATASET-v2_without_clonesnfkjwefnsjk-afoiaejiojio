//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: irregular
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

int main(){
    int temp, humidity, wind_speed, cloud_cover, weather_type;
    char weather_desc[20];
    srand(time(NULL));

    for(int i=1; i<=7; i++){
        printf("\nDay %d:\n", i);

        temp = rand()%31 - 10; //Temperature range from -10 to 20
        humidity = rand()%101; //Humidity range from 0 to 100
        wind_speed = rand()%11 + 5; //Wind speed range from 5 to 15
        cloud_cover = rand()%101; //Cloud cover range from 0 to 100

        if(temp >= 0){
            printf("Temperature: %d degrees Celsius\n", temp);
        }
        else{
            printf("Temperature: %d degrees Celsius (Freezing)\n", temp);
        }

        if(humidity >= 75){
            printf("Humidity: Very High\n");
        }
        else if(humidity >= 50 && humidity < 75){
            printf("Humidity: High\n");
        }
        else if(humidity >= 25 && humidity < 50){
            printf("Humidity: Moderate\n");
        }
        else{
            printf("Humidity: Low\n");
        }

        if(wind_speed >= 10){
            printf("Wind Speed: %d m/s (Strong)\n", wind_speed);
        }
        else{
            printf("Wind Speed: %d m/s\n", wind_speed);
        }

        if(cloud_cover >= 75){
            printf("Cloud Cover: Very High\n");
        }
        else if(cloud_cover >= 50 && cloud_cover < 75){
            printf("Cloud Cover: High\n");
        }
        else if(cloud_cover >= 25 && cloud_cover < 50){
            printf("Cloud Cover: Moderate\n");
        }
        else{
            printf("Cloud Cover: Low\n");
        }

        if(temp >= 20 && humidity >= 75 && wind_speed >= 10){
            weather_type = 1;
            strcpy(weather_desc, "Thunderstorm");
        }
        else if(temp >= 20 && humidity >= 75 && wind_speed < 10){
            weather_type = 2;
            strcpy(weather_desc, "Rainy");
        }
        else if(temp >= 20 && humidity < 75 && wind_speed >= 10){
            weather_type = 3;
            strcpy(weather_desc, "Sunny");
        }
        else if(temp >= 20 && humidity < 75 && wind_speed < 10){
            weather_type = 4;
            strcpy(weather_desc, "Cloudy");
        }
        else if(temp < 0 && humidity >= 75 && wind_speed >= 10){
            weather_type = 5;
            strcpy(weather_desc, "Snowy");
        }
        else if(temp < 0 && humidity >= 75 && wind_speed < 10){
            weather_type = 6;
            strcpy(weather_desc, "Foggy");
        }
        else{
            weather_type = 7;
            strcpy(weather_desc, "Mixed");
        }

        printf("Weather Type: %s\n\n", weather_desc);
    }

    return 0;
}