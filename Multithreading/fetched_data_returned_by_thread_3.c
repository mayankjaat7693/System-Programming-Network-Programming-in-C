#include<stdio.h>
#include<stdlib.h>
#include<pthread.h>

struct data_wrapper
{
int num1;
int num2;
};

struct result_wrapper
{
int sum;
int product;
};

void * sam(void *ptr)
{
struct result_wrapper *k;
k=(struct result_wrapper*)malloc(sizeof(struct result_wrapper));
if(k!=NULL)
{
struct data_wrapper *p;
p=(struct data_wrapper*)ptr;
k->sum=p->num1+p->num2;
k->product=p->num1*p->num2;
pthread_exit((void*)k);
}
else
{
return NULL;
}
}

int main()
{
struct data_wrapper data;
data.num1=20;
data.num2=30;
struct result_wrapper *k;
int status;
pthread_t user_thread;
status=pthread_create(&user_thread,NULL,sam,(void *)&data);
if(status!=0)
{
printf("Unable to create user theard\n");
return 0;
}
pthread_join(user_thread,(void**)&k);
printf("Total is: %d\n",k->sum);
printf("Product is: %d\n",k->product);
free(k);
return 0;
}

