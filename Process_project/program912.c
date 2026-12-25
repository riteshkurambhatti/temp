#include<stdio.h>
#include<unistd.h>
#include<stdlib.h>
#include<fcntl.h>
#include<string.h>

void ShowProcessInformation(int pid)
{
    FILE * fp = NULL;
    char line[80];
    char FileName[100];

    sprintf(FileName,"/proc/%d/status",pid);

    printf("Accessing the file information from %s\n",FileName);

    fp = fopen(FileName,"r");

    if(fp ==NULL)
    {
        printf("Unable to access system file");
        return;
    }

    printf("-------------------------------------------------\n");
    printf("-------------Process Information-----------------\n");
    printf("-------------------------------------------------\n");

    while(fgets(line,sizeof(line),fp)!=NULL)
    {
        if(strncmp(line,"Name:",5)==0||
              strncmp(line,"Pid:",4)==0||  
                 strncmp(line,"State:",6)==0||
                     strncmp(line,"Threads:",8)==0)
        {
             printf("%s\n",line);
        }
        //
       
    }

}
int main()
{
    
    int PID = 0;
    printf("-------------------------------------------------\n");
    printf("----------Marvellous Process Inpesector----------\n");
    printf("-------------------------------------------------\n");

    printf("Enter the pid of a process that you want to inspect\n");
    scanf("%d",&PID);

    if(PID<=0)
    {
        printf("Invalid PID\n");
        return -1;
    }

    ShowProcessInformation(PID);
    return 0;
}