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
    int fd = open("/dev/ttyS0",O_RDWR | O_NOCTTY);
    if(fd<0)
    {
        printf("UART isn't open\n\r");
        return 0;
    }
    else
    {
        printf("UART open succesfully\n\r");


char data_tx[]="12,1000,255";
write(fd,data_tx,strlen(data_tx));
while((scanf("0 for stop reading"))!=0)
{
    char data_rx[100];
int n = read(fd,data_rx,sizeof(data_rx));
if(n>0)
{
    data_rx[n]="\0";
    printf("Received: %s\r\n",data_rx);
}
}

int pi = pigpio_start(NULL,NULL);

    if (pi < 0)
    {
   printf("pigpio initialisation failed\n\r");
    }
    else
    {
   printf("pigpio initialised okay\n\r");
    }

set_PWM_frequency(pi,pin,freq);
set_PWM_dutycycle(pi,pin,duty);
pigpio_stop(pi);

    return 1;
}

}

