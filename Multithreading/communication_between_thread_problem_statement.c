#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<pthread.h>

struct producer_wrapper
{
int *ptr;
int start_at;
int end_at;
};

struct consumer_wrapper
{
int *ptr;
int number_of_numbers_to_consume;
};

void * producer(void *ptr)
{
struct producer_wrapper *p;
p=(struct producer_wrapper*)ptr;
for(int i=p->start_at;i<p->end_at;++i)
{
*(p->ptr)=i;
printf("Produced: %d\n",i);
}
return NULL;
}

void * consumer(void *ptr)
{
struct consumer_wrapper *p;
int j;
p=(struct consumer_wrapper*)ptr;
for(int i=0;i<p->number_of_numbers_to_consume;++i)
{
j=*(p->ptr);
printf("Consumed: %d\n",j);
}
return NULL;
}

int main()
{
struct producer_wrapper pw1;
struct consumer_wrapper cw1;
pthread_t t1,t2;
int result,common_medium;
pw1.ptr=&common_medium;
pw1.start_at=101;
pw1.end_at=201;

cw1.ptr=&common_medium;
cw1.number_of_numbers_to_consume=100;
result=pthread_create(&t1,NULL,producer,(void*)&pw1);
if(result!=0)
{
printf("Unable to create t1 thread\n");
exit(-1);
}

result=pthread_create(&t2,NULL,consumer,(void*)&cw1);
if(result!=0)
{
printf("Unable to create t2 thread\n");
exit(-1);
}

pthread_join(t1,NULL);
pthread_join(t2,NULL);
return 0;
}
