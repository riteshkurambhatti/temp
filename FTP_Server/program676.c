#include<stdio.h>

int main(int argc , char * argv[])
{
    printf("Number of command line argument are :%d\n",argc);

    if(argc != 5)
    {
        printf("Uable to procied as invalid number of arguments\n");

        printf("Please provide:\n");
        printf("IP address\n Port number\n Targeted file\n New file name\n");
        
        return -1;
    }

    printf("Executiable name:%s\n",argv[0]);
    printf("IP addres:%s\n",argv[1]);
    printf("Port number:%s\n",argv[2]);
    printf("Targeted File:%s\n",argv[3]);
    printf("New File name:%s\n",argv[4]);

    return 0;
}