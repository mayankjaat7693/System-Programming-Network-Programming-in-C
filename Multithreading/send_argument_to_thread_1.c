#include<stdio.h>
#include<pthread.h>
#include<stdlib.h>
struct data_wrapper
{
int num1;
int num2;
};

void *sam(void *ptr)
{
struct data_wrapper *p;
p=(struct data_wrapper * )ptr;
int sum=p->num1+p->num2;
printf("Total is: %d\n",sum);
return NULL;
}

int main()
{
pthread_t user_thread;
int status;
struct data_wrapper *data;
data=(struct data_wrapper*)malloc(sizeof(struct data_wrapper));
data->num1=20;
data->num2=40;
status=pthread_create(&user_thread,NULL,sam,(void *)data);
if(status==1)
{
printf("Unable to create thread\n");
return 0;
}
pthread_join(user_thread,NULL);
return 0;
}
