#include<stdlib.h>
#include<netdb.h>
#include<sys/socket.h>
#include<arpa/inet.h>
#include<unistd.h>
#include<string.h>
#include<stdio.h>
#include<errno.h>

int main()
{
char request_data[1025];
char response_data[1025];

size_t request_data_size;
size_t response_data_size;

ssize_t bytes_sent,bytes_received;

struct sockaddr_storage client_sockaddr_storage;
socklen_t client_sockaddr_storage_size;
struct sockaddr_in *client_sockaddr_in;
int client_socket_descriptor;

char client_ip[16];
unsigned short int client_port;

struct addrinfo hints;
int server_socket_descriptor;
int result;
struct addrinfo *ptr2top_node,*t;

// setup hints struture
memset(&hints,0,sizeof(hints));
hints.ai_family=AF_INET;            // set IPv4
hints.ai_socktype=SOCK_STREAM;     // TCP 
hints.ai_flags=AI_PASSIVE;          // Socket will be capable of accepting request 

// step 1 complete : We have created a struct and specified our preferences

result=getaddrinfo(NULL,"9696",&hints,&ptr2top_node);
if(result==-1)
{
printf("Error No: %d\n",errno);
printf("Error: %s\n",gai_strerror(errno));
return EXIT_FAILURE;
}
// getaddinfo return 0 if it succeeds

/*
1st argument is NULL and hints.ai_flags is st to AI_PASSIVE.
hence the whenever the socket will be bound it will be bound to wildcard
IP which means that whenever a request arrives on any IP of this machine
and the port number in request is 9696 , in that case the socket will be recieve the request

2nd argument is port number is string form

3rd argument is the address of struct addrinfo in which we have special our preferences 

4th argumnet : address of a pointer of type the getaddrinfo function will generate a linked list and will 
               assign the address of the top node to the pointer whose address we have passed as 4th argument

members of struct addrinfo are as follows
ai_family
ai_socktype
ai_flags
----- we populated the three members -----
in the linked kist that getaddrinfo will created,the remaining members (as request) will get populated
ai_protocol 
ai_addr
ai_addrlen
ai_connonname
*/
for(t=ptr2top_node;t!=NULL;t=t->ai_next)
{
server_socket_descriptor=socket(t->ai_family,t->ai_socktype,t->ai_protocol);
if(server_socket_descriptor==-1)continue;
// socket creation failed,the information in the current mode could not be implemented to create a socket 

result=bind(server_socket_descriptor,t->ai_addr,t->ai_addrlen);
if(result==-1)
{
close(server_socket_descriptor);
// Socket get create but bind failed 
// hence resource associated will created socket need t be released
}
else
{
break;
}
}
// next line is improtant to avoid memory leaks
freeaddrinfo(ptr2top_node); // to free the whole linked list

//none of the nodes in the linked kist helped us in creating socket or binding it
if(t==NULL)
{
printf("Socket support is not available\n");
return EXIT_FAILURE;
}
//if the control reaches here,it means a socket got created
// it is capable to accepting requests it has been bound to port 9696
// Now lets put the socket in listening mode

result=listen(server_socket_descriptor,100);
if(result==-1)
{
printf("Unable to listen connection\n");
printf("Error: %s\n",strerror(errno));
close(server_socket_descriptor);
return EXIT_FAILURE;
}
/*
1st argument : the descriptor of the created socket

2nd argument : size of the backing queue we need to accept the request from 
               underlying queue lets say a request arrives we accept it and
               we are processing it at that time 110 requests arrive,
               they will get added to queue (only 100) 10 request will be ignored,
NOTE : Not Refused
       if the request is ignore client will retry for certain number of times 
       if refused then client won't try again.Hence it's important to understand that
       after tge backuing queue is full and a request arrives, it will be ignored not refused
*/

while(1)
{
// accepting connection from backlog queue
// if backlog is empty wait for connection
printf("Server is ready to accept connection on port 9696\n");
client_sockaddr_storage_size=sizeof(struct sockaddr_storage);
client_socket_descriptor=accept(server_socket_descriptor,(struct sockaddr *)&client_sockaddr_storage,&client_sockaddr_storage_size);
if(client_socket_descriptor==-1)
{
printf("Unable to accept connection request\n");
printf("Error: %s\n",strerror(errno));
continue;
}

printf("connection request arrived and accepted\n");
if(client_sockaddr_storage_size<=sizeof(struct sockaddr_storage))
{
if(client_sockaddr_storage.ss_family==AF_INET)
{
client_sockaddr_in=(struct sockaddr_in*)&client_sockaddr_storage;
// extract IP or port of client
strcpy(client_ip,inet_ntoa(client_sockaddr_in->sin_addr));
client_port=ntohs(client_sockaddr_in->sin_port);
printf("client IP/PORT is %s(%u)\n",client_ip,client_port);
}
}
else
{
printf("Unable to determine client IP/PORT\n");
}
// extract request data
bytes_received=recv(client_socket_descriptor,request_data,request_data_size,0);
if(bytes_received==0)
{
printf("connection closed by peer\n");
}
if(bytes_received==-1)
{
if(errno==EINTR)
{
printf("Recieving interrupted\n");
}
else 
{
printf("Unable to receive request data\n");
printf("Error: %s\n",strerror(errno));
}
}
if(bytes_received>0)
{
request_data[bytes_received]='\0';
printf("Request data is as follows\n");
printf("%s\n",request_data);
}
// send response data
strcpy(response_data,"Thank you for calling, Mayank jaat");
response_data_size=strlen(response_data);
bytes_sent=send(client_socket_descriptor,response_data,response_data_size,0);
if(bytes_sent==0)
{
printf("connection closed by peer\n");
}
if(bytes_sent==-1)
{
if(errno==EINTR)
{
printf("Sending Interrupted\n");
}
else
{
printf("Unable to sent response data\n");
printf("Error: %s\n",strerror(errno));
}
}
if(bytes_sent!=-1 && bytes_sent<response_data_size)
{
printf("Unable to send all response data\n");
}
if(bytes_sent==response_data_size)
{
printf("Response data is send as follows\n");
printf("%s\n",response_data);
}
// close client connection
close(client_socket_descriptor);
}
close(server_socket_descriptor);
return EXIT_SUCCESS;
}

