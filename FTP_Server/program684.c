/*
    Client apllication
*/

#include<stdio.h>
#include<fcntl.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>
#include<sys/socket.h>
#include<sys/stat.h>
#include<netinet/in.h>
#include<arpa/inet.h>
#include<stdbool.h>

///////////////////////////////////////////
//  
// Commandline Argument Application
//  1st Argument: IP address
//  2st Argument: Port number
//  3st Argument: Targeted file
//  4st Argument: new file name
//  
//  ./client 127.0.0.1  9000    Demo.txt A.txt
//   argv[0] argv[1]   argv[2] argv[3]  argv[4] 
//  
//      argc = 5;
///////////////////////////////////////////

int main(int argc , char * argv[])
{
    int Sock = 0;
    int iRet = 0;
    int Port = 0;              // argv [2]

    char * ip = NULL;          //argv[1]
    char * Filename = NULL;    //argv[3]
    char * Outfilename = NULL; //argv[4]

    struct sockaddr_in ServerAddr;

    if(argc < 5 || argc > 5)
    {
        printf("Unable to procced as invalid number of arguments\n");
        printf("Please provide below argument:\n");
        printf("1st Argument: IP address\n");
        printf(" 2st Argument: Port number\n");
        printf("3st Argument: Targeted file\n");
        printf("4st Argument: new file name\n");

        return -1;
    }

    // store command line arguments into variables
    ip = argv[1];
    Port = atoi(argv[2]);
    Filename = argv[3];
    Outfilename = argv[4];

    //////////////////////////////////////////////////
    // Step 1 : Create a TCP socket
    //////////////////////////////////////////////////

    Sock = socket(AF_INET,SOCK_STREAM,0);

    if(Sock<0)
    {
        printf("Unable to create the client socket\n");
        return -1;
    }


    //////////////////////////////////////////////////
    // Step 2 : Connect with server
    //////////////////////////////////////////////////

    memset(&ServerAddr,0,sizeof(ServerAddr));


    ServerAddr.sin_family = AF_INET;
    ServerAddr.sin_port = htons(Port);

    //Convert the ip address into binary format

    inet_pton(AF_INET,ip,&ServerAddr.sin_addr);

    iRet = connect(Sock,(struct sockaddr*)&ServerAddr,sizeof(ServerAddr));

    if(iRet == -1)
    {
        printf("Unable t connect\n");
        close(Sock);

        return -1;
    }

    //Sending file name to server
    write(Sock,Filename,strlen(Filename));



    return 0;
}// End of main
