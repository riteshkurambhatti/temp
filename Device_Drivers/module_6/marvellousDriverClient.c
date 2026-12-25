#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<fcntl.h>
#include<string.h>

#define DEVICE_PATH "/dev/marvellous_driver"
#define BUFFER_SIZE 1024


int main()
{
    int fd = 0;
    int iRet =0;
    char read_buffer[BUFFER_SIZE];
    char write_buffer[BUFFER_SIZE];

    printf("Opining the Marvellous device...\n");

    //cat /dev/marvellous_driver
    fd = open(DEVICE_PATH,O_RDWR);
    if(fd < 0)
    {
        printf("Unable to open the file\n");
        return -1;
    }
    printf("Marvellous device opened successfully...\n");

    printf("Enter the data from Marvellous Driver\n");
    fgets(write_buffer,BUFFER_SIZE,stdin);

    write_buffer[strcspn(write_buffer,"\n")]=0;

    printf("Writing to Marvellous Device\n");

    //echo "Jay Ganesh..." > /dev/marvellous_Driver

    iRet = write(fd,write_buffer,strlen(write_buffer));

    if(iRet < 0)
    {
        printf("ERROR : Unable to write into Marvellous device\n");
        close(fd);
        return -1;
    }
    printf("Sucess : Data Successfully written into marvellous driver\n");


    printf("Reading the data from the marvellous driver\n");

    //cat /dev/marvellou_driver
    iRet = read(fd,read_buffer,BUFFER_SIZE);
    if(iRet < 0)
    {
        printf("Error : Unable to read from marvellous driver\n");
        close(fd);
        return -1;

    }
    read_buffer[iRet] = '\0';
    printf("Success : Data is read successfully :%s\n",read_buffer);
    printf("Closing the marvellous driver\n");
    close(fd);
  

    return 0;
}