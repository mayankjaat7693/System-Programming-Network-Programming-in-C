#include<stdlib.h>
#include<stdio.h>
#include<string.h>
#include<sys/socket.h>
#include<unistd.h>
#include<arpa/inet.h>
#include<netdb.h>
#include<errno.h>

int main(int argc,char *argv[])
{
struct addrinfo hints,*ptr2top_node,*t;
struct sockaddr_storage client_sockaddr_storage;
struct sockaddr_in *client_sockaddr_in;
socklen_t client_sockaddr_storage_size;
int result,client_socket_descriptor;
char *response_data;
char request_data[1025];
size_t response_data_size,request_data_size;
ssize_t bytes_sent,bytes_received;
char client_ip[16];
short unsigned int client_port;
char *ip_of_server_machine;
char *port_of_server_machine;
bytes_received=0;
if(argc!=4)
{
printf("Usage : client.out   IP  PORT  MESSAGE\n");
return EXIT_FAILURE;
}

ip_of_server_machine=argv[1];
port_of_server_machine=argv[2];

memset(&hints,0,sizeof(hints));
hints.ai_family=AF_INET;
hints.ai_socktype=SOCK_STREAM;

result=getaddrinfo(ip_of_server_machine,port_of_server_machine,&hints,&ptr2top_node);
if(result==-1)
{
printf("Error: %s\n",gai_strerror(errno));
return EXIT_FAILURE;
}

for(t=ptr2top_node;t!=NULL;t=t->ai_next)
{
client_socket_descriptor=socket(t->ai_family,t->ai_socktype,t->ai_protocol);
if(client_socket_descriptor==-1)continue;

result=connect(client_socket_descriptor,t->ai_addr,t->ai_addrlen);
if(result==-1)
{
printf("Unable to connect with server\n");
close(client_socket_descriptor);
continue;
}
break;
}
freeaddrinfo(ptr2top_node);
if(t==NULL)
{
printf("Unable to connect to %s(%s)\n",ip_of_server_machine,port_of_server_machine);
return EXIT_FAILURE;
}

printf("client connection with server establish\n");
client_sockaddr_storage_size=sizeof(struct sockaddr_storage);
result=getsockname(client_socket_descriptor,(struct sockaddr *)&client_sockaddr_storage,&client_sockaddr_storage_size);
if(result==0)
{
if(client_sockaddr_storage_size<sizeof(struct sockaddr_storage))
{
client_sockaddr_in=(struct sockaddr_in*)&client_sockaddr_storage;
strcpy(client_ip,inet_ntoa(client_sockaddr_in->sin_addr));
client_port=ntohs(client_sockaddr_in->sin_port);
printf("client IP/PORT is %s(%u)\n",client_ip,client_port);
}
}
else
{
printf("Unable to determine client IP/PORT\n");
}
// send data
response_data=argv[3];
response_data_size=strlen(response_data);
bytes_sent=send(client_socket_descriptor,response_data,response_data_size,0);
if(bytes_sent==0)
{
printf("connection close by peer\n");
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
printf("Unable to send all data\n");
}
if(bytes_sent==response_data_size)
{
printf("Response data send as follows\n");
printf("%s\n",response_data);
}
bytes_received=recv(client_socket_descriptor,request_data,request_data_size,0);
if(bytes_received==0)
{
printf("connection closed by peer\n");
}
if(bytes_received==-1)
{
if(errno==EINTR)
{
printf("Receiving Interrupted\n");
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
printf("Received data is receive as follows\n");
printf("%s\n",request_data);
}
close(client_socket_descriptor);
return EXIT_SUCCESS;
}
