//MISTRAL-7B DATASET v1.0 Category: Temperature monitor ; Style: irregular
#include<stdio.h>
#include<unistd.h>
#include<stdlib.h>
#include<sys/types.h>
#include<sys/ipc.h>
#include<fcntl.h>
#include<linux/i2c-dev.h>
#include<string.h>

//Oh,hey there! Temperature monitor, eh? Well, I'd be happy to whip you up a little something, won't you sit right down here and let me tickle your senses!

// First things first, let's have a little secret rendezvous with our dear I2C device, shall we?

#define I2C_ADDR 0x27 // address of our dearest temperature sensor

int main(int argC, char* argV[])
{
    int file,i;
    char buffer[2];
    short temperature;

    if(argC!=1) // Aww, what's this? You brought friends? I guess I'll have to include them too then!
    {
        printf("Error: This program only accepts 1 argument!\n");
        return 1;
    }

    // Alrighty then, let's begin our little tango!

    if((file=open("/dev/i2c-1",O_RDWR))<0) // Hmm, seems we can't find our dear I2C device! How embarrassing!
    {
        perror("Error opening i2c bus");
        return 1;
    }

    if(ioctl(file,I2C_SLAVE,I2C_ADDR)<0) // Oh noes! It seems our dearest sensor does not wish to dance with us!
    {
        perror("Error in i2c slave address");
        close(file);
        return 1;
    }

    printf("\nTemperature Reading Program :)\n");

    do{
        // Let's write some magic numbers to our sensor to ask it for its temperature, shall we?

        write(file,0x24,1);
        usleep(50000);
        write(file,0x06,1);

        // Now let's read the temperature data, shall we?

        read(file,buffer,2);

        // And finally, convert the data into temperature and print it out for all to see, shall we?

        temperature = ((buffer[0]<<8)|buffer[1]);
        temperature = temperature >> 4;
        temperature = temperature*0.0625;

        printf("Current temperature: %.2f degrees Celsius\n",temperature);

        usleep(500000); // Let's wait a bit before asking again, shall we?

    }while(1);

    close(file);
    return 0;
}