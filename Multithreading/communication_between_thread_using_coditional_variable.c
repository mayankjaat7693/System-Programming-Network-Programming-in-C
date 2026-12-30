#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<pthread.h>
#define boolean int 
#define TRUE 1
#define FALSE 0

struct producer_wrapper
{
int *ptr;
int start_at;
int end_at;
boolean *produce_or_not_flag;
pthread_mutex_t *mtx;
pthread_cond_t *conditional_variable;
};

struct consumer_wrapper
{
int *ptr;
int number_of_numbers_to_consume;
pthread_cond_t *conditional_variable;
pthread_mutex_t *mtx;
boolean *produce_or_not_flag;
};

void * producer_process(void *ptr)
{
struct producer_wrapper *p;
int result;
p=(struct producer_wrapper*)ptr;

result=pthread_mutex_lock(p->mtx);
if(result!=0)
{
printf("Unable to acquire lock\n");
exit(-1);
}
for(int i=p->start_at;i<p->end_at;++i)
{
if(*p->produce_or_not_flag)
{
result=pthread_cond_wait(p->conditional_variable,p->mtx);
if(result!=0)
{
printf("Unable to wait\n");
exit(-1);
}
}

*(p->ptr)=i;
printf("Produced: %d\n",i);
*p->produce_or_not_flag=TRUE;
result=pthread_cond_signal(p->conditional_variable);
if(result!=0)
{
printf("Unable to single\n");
exit(-1);
}
}

result=pthread_mutex_unlock(p->mtx);
if(result!=0)
{
printf("Unable to release lock\n");
exit(-1);
}
return NULL;
}

void * consumer_process(void *ptr)
{
struct consumer_wrapper *p;
int j,result;
p=(struct consumer_wrapper*)ptr;

result=pthread_mutex_lock(p->mtx);
if(result!=0)
{
printf("Unable to acquire lock for mutex\n");
exit(-1);
}
for(int i=0;i<p->number_of_numbers_to_consume;++i)
{
if(!*(p->produce_or_not_flag))
{
result=pthread_cond_wait(p->conditional_variable,p->mtx);
if(result!=0)
{
printf("Unable to wait\n");
exit(-1);
}
}
j=*(p->ptr);
printf("Consumed: %d\n",j);
*p->produce_or_not_flag=FALSE;
result=pthread_cond_signal(p->conditional_variable);
if(result!=0)
{
printf("Unable to signal\n");
exit(-1);
}
}
result=pthread_mutex_unlock(p->mtx);
if(result!=0)
{
printf("Unable to release lock of mutex\n");
exit(-1);
}
return NULL;
}

int main()
{
struct producer_wrapper pw1;
struct consumer_wrapper cw1;
pthread_t t1,t2;
boolean produce_or_not_flag=FALSE;
pthread_mutex_t mutex;
pthread_cond_t conditional_variable;
int result,common_medium;

result=pthread_mutex_init(&mutex,NULL);
if(result!=0)
{
printf("Unable to create mutex\n");
exit(-1);
}

result=pthread_cond_init(&conditional_variable,NULL);
if(result!=0)
{
printf("Unable to create conditional variable\n");
exit(-1);
}

pw1.ptr=&common_medium;
pw1.start_at=101;
pw1.end_at=201;
pw1.produce_or_not_flag=&produce_or_not_flag;
pw1.mtx=&mutex;
pw1.conditional_variable=&conditional_variable;

cw1.ptr=&common_medium;
cw1.number_of_numbers_to_consume=100;
cw1.produce_or_not_flag=&produce_or_not_flag;
cw1.mtx=&mutex;
cw1.conditional_variable=&conditional_variable;

result=pthread_create(&t1,NULL,producer_process,(void*)&pw1);
if(result!=0)
{
printf("Unable to create t1 thread\n");
exit(-1);
}

result=pthread_create(&t2,NULL,consumer_process,(void*)&cw1);
if(result!=0)
{
printf("Unable to create t2 thread\n");
exit(-1);
}

pthread_join(t1,NULL);
pthread_join(t2,NULL);
pthread_cond_destroy(&conditional_variable);
pthread_mutex_destroy(&mutex);
return 0;
}
