#include<stdio.h>
#include<stdlib.h>
#include<pthread.h>

struct data_wrapper
{
int num1;
int num2;
};

void * sam(void *ptr)
{
int *k;
k=(int*)malloc(sizeof(int));
if(k!=NULL)
{
struct data_wrapper *p;
p=(struct data_wrapper*)ptr;
*k=p->num1+p->num2;
return (void*)k;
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
int *k;
int status;
pthread_t user_thread;
status=pthread_create(&user_thread,NULL,sam,(void *)&data);
if(status!=0)
{
printf("Unable to create user theard\n");
return 0;
}
pthread_join(user_thread,(void**)&k);
printf("Total is: %d\n",*k);
free(k);
return 0;
}

