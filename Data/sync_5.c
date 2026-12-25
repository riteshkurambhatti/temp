#include<unistd.h>
#include<stdio.h>
#include<fcntl.h>
#include<string.h>
#include<errno.h>


int main()
{
    int fd = 0;
    char Buffer[] = "indiaismycountry";
    int iRet = 0;
    fd = open("Demo.txt",O_CREAT | O_WRONLY | O_APPEND,0777); // imp
    if(fd<0)
    {
        printf("Uable to open the file\n");
        printf("Reason : %s\n",strerror(errno));

        return -1;
    }

    printf("File succesfully oprn with fd : %d\n",fd);
    iRet = write(fd,Buffer,16);
    printf("%d Bytes gets succsfully written\n",iRet);
    
    fdatasync(fd); 

    // process is in wating state 
    close(fd);

    
    return 0;
}