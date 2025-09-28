#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <pigpiod_if2.h>
#include <fcntl.h>
#include <unistd.h>
#include <termios.h>
int freq, duty, pin;

int main()
{

   if(!open("/dev/ttyS0",O_RDWR))
    {
        printf("UART isn't open");
        return 0;
    }
    else
    {
        printf("UART open succesfully");
        return 1;
    }


    int pi = pigpio_start(NULL,NULL);

    if (pi < 0)
{
   printf("pigpio initialisation failed");
}
else
{
   printf("pigpio initialised okay");
}

set_PWM_frequency(pi,pin,freq);
set_PWM_dutycycle(pi,pin,duty);
pigpio_stop(pi);

    return 0;
}



