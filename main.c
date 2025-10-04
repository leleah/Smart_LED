#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <pigpiod_if2.h>
#include <fcntl.h>
#include <unistd.h>
#include <termios.h>
int fd, freq, duty, pin;
char rx_data[100];
int main()
{
    fd=open("/dev/ttyS0",O_RDWR | O_NONBLOCK);
   if(fd<0)
    {
        printf("file isn't open\r\n");
        return 0;
    }
    else
    {
        printf("file open succesfully\r\n");


char tx_data[]="5,1000,255\r\n\0";
usleep(500);

tcflush(fd, TCIFLUSH); //clean old data

write(fd,tx_data,strlen(tx_data));

int byte,count=0;
char line[100];

while(1)
{
    byte = read(fd,&rx_data[count],1);
    if(byte>0)
    {
        count++;
        if(count>=strlen(tx_data))
        {
            break;
        }
    }


}
//printf("RX-buffer=%s\r\n",rx_data);
sleep(1);

}
sscanf(rx_data,"%d,%d,%d",&pin,&freq,&duty);
printf("PIN=%d ",pin);
printf("FREQ=%d ",freq);
printf("DUTY=%d \r\n",duty);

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



