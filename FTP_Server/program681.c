#include<stdio.h>
#include<unistd.h>
#include<stdlib.h>
int main()
{
    int iRet = 0;
    iRet = fork();

    if(iRet ==0)
    {
        printf("Child process is running with pid:%d\n",getpid());

    }
    else
    {
        printf("parent process is running with pid : %d\n",getpid());
        printf("Pid of child is: %d\n",iRet);

    }


    return 0;
}