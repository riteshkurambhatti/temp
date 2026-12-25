/*
    : client code
*/

#include<stdio.h>       // printf scanf
#include<stdlib.h>      // malloc free
#include<string.h>      // memset

#include<unistd.h>      //close,write ,read
#include<fcntl.h>       //creat , unlink

#include<netinet/in.h>  //sockaddr_in,htons
#include<sys/socket.h>  //socket bind accept listen connect
#include<arpa/inet.h>


int main()
{
    int ServerSocketFD =0;
    int iRet = 0;
    int port = 11000;
    char Buffer[1024] = {'\0'};
    struct sockaddr_in ServerAddr;



    //step 1 : Create TCP Socket
    ServerSocketFD=socket(AF_INET,SOCK_STREAM,0);

    if(ServerSocketFD < 0)
    {
        printf("Unable to create socket\n");
        return -1;
    }
    printf("Socket gets created with fd :%d\n",ServerSocketFD);

    //step 2 : Connect with server
    memset(&ServerAddr,0,sizeof(ServerAddr));

    ServerAddr.sin_family = AF_INET;
    ServerAddr.sin_port = htons(port);

    // 127.0.0.1 convert to binanary form
    inet_pton(AF_INET,"127.0.0.1",&ServerAddr.sin_addr);


    iRet = connect(ServerSocketFD,(struct sockaddr*)&ServerAddr,sizeof(ServerAddr));

    if(iRet == -1)
    {
        printf("Unable to connect with server \n");
        return -1;
    }
    printf("Client sucessfully connected with server\n");

    //step 3 : read the data from server

    iRet = read(ServerSocketFD,Buffer,sizeof(Buffer)-1);

    if(iRet <= 0)
    {
        printf("Unable t read the data from the server\n");
        return -1;
    }
    printf("Data from server is %s\n",Buffer);

    // step 4 : close all recources
    close(ServerSocketFD);

    printf("Terminating the client application\n");

    
    return 0;
}