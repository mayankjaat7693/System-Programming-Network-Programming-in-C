#include<stdio.h>
#include<stdlib.h>
#include<pthread.h>
// won't do this

struct data_wrapper
{
int num1;
int num2;
int sum;
};

void * sam(void *ptr)
{
struct data_wrapper *p;
int sum;
p=(struct data_wrapper*)ptr;
sum=p->num1+p->num2;
return (void *)sum;
}

int main()
{
struct data_wrapper data;
int x;
data.num1=20;
data.num2=30;
int status;
pthread_t user_thread;
status=pthread_create(&user_thread,NULL,sam,(void *)&data);
if(status!=0)
{
printf("Unable to create user theard\n");
return 0;
}
pthread_join(user_thread,(void**)&x);
printf("Total is: %d\n",x);
return 0;
}

