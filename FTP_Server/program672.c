/*
    : server code
*/

#include<stdio.h>       // printf scanf
#include<stdlib.h>      // malloc free
#include<string.h>      // memset

#include<unistd.h>      //close,write ,read
#include<fcntl.h>       //creat , unlink

#include<netinet/in.h>  //sockaddr_in,htons
#include<sys/socket.h>  //socket bind accept listen connect

/*
    struct sockaddr
    {
        sa_family_t sa_family;
        char sa_data[14];
    }

*/

int main()
{
    int ServerSocket = 0;
    int iRet = 0;
    int port = 11000;
    int ClienSocketFD = 0;
    char * message = "Jay Ganesh from server\n";
    
    struct sockaddr_in ServerAddr; // creating the object of struct sockadrr

    // step1 : creat the TCP socket
    ServerSocket = socket(AF_INET,SOCK_STREAM,0);

    if(ServerSocket < 0)
    {
        printf("Unable to creat socket\n");
        return -1;
    }
    printf("Socket gets created succesfully with fd :%d\n",ServerSocket);

    // step2 : Attach the socket to IP adress and port number
   
    //set memory with zero
    memset(&ServerAddr,0,sizeof(ServerAddr));

    //fill the structure
    ServerAddr.sin_family = AF_INET;
    ServerAddr.sin_addr.s_addr = INADDR_ANY;//AF_INT addr
    ServerAddr.sin_port = htons(port);

    //call to bind
    iRet = bind(ServerSocket,(struct sockaddr*) &ServerAddr,sizeof(ServerAddr));


    if(iRet == -1)
    {
        printf("Bind syetem call fail\n");
        close(ServerSocket);
        return -1;
    }

    printf("Bind operation with socket is succesfull\n");

    //step3 : mark the socket as the active socket 
   
    iRet = listen(ServerSocket,11);  // backlog handel the request

    if(iRet == -1)
    {
        printf("unable to convert socket in listen mode\n");
        return -1;
    }

    printf("Server is live at port %d\n",port);

    //step 4: Accept new socket request 

    ClienSocketFD=accept(ServerSocket,NULL,NULL);

    if(ClienSocketFD == -1)
    {
        printf("Unable to accept request from client\n");
        return -1;
    }
    printf("Request accepted by server\n");

    //step 5 : Send the message to client

    write(ClienSocketFD,message,strlen(message));

    // step 6 : close all resources

    close(ClienSocketFD);
    close(ServerSocket);

    printf("Terminating the server application\n");

    return 0;
}