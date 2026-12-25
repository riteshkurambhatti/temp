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


int main()
{
    int ServerSocketFD =0;

    //step 1 : Create TCP Socket
    ServerSocketFD=socket(AF_INET,SOCK_STREAM,0);

    if(ServerSocketFD < 0)
    {
        printf("Unable to create socket\n");
        return -1;
    }
    printf("Socket gets created with fd :%d\n",ServerSocketFD);
  
    

   

    
    return 0;
}