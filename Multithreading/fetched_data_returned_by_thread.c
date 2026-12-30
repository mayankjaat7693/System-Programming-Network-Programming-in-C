#include<stdio.h>
#include<stdlib.h>
#include<pthread.h>

struct data_wrapper
{
int num1;
int num2;
int sum;
};

void * sam(void *ptr)
{
struct data_wrapper *p;
p=(struct data_wrapper*)ptr;
p->sum=p->num1+p->num2;
return NULL;
}

int main()
{
struct data_wrapper data;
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
pthread_join(user_thread,NULL);
printf("Total is: %d\n",data.sum);
return 0;
}

