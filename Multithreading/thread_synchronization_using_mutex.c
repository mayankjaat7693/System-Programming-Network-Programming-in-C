#include<stdio.h>
#include<pthread.h>
#include<unistd.h>
#include<stdlib.h>

struct data_wrapper
{
int *ptr;
int number;
pthread_mutex_t *mtx;
};

void * do_something(void *ptr)
{
struct data_wrapper *p;
int result;
p=(struct data_wrapper*)ptr;

result=pthread_mutex_lock(p->mtx);
if(result!=0)
{
printf("Unable to acquire lock\n");
exit(-1);
}
*(p->ptr)=p->number;
printf("Kept : %d\n",*p->ptr);
sleep(1);
printf("peeking whatever was kept: %d\n",*p->ptr);
result=pthread_mutex_unlock(p->mtx);
if(result!=0)
{
printf("Unable to release lock\n");
exit(-1);
}
return NULL;
}

int main()
{
struct data_wrapper dw1,dw2,dw3;
pthread_t t1,t2,t3;
pthread_mutex_t mutex;
int result,common_place;
dw1.ptr=&common_place;
dw1.number=101;
dw1.mtx=&mutex;

dw2.ptr=&common_place;
dw2.number=102;
dw2.mtx=&mutex;

dw3.ptr=&common_place;
dw3.number=103;
dw3.mtx=&mutex;

result=pthread_mutex_init(&mutex,NULL);

result=pthread_create(&t1,NULL,do_something,(void *)&dw1);
if(result!=0)
{
printf("unable to create t1 thread\n");
exit(-1);
}

result=pthread_create(&t2,NULL,do_something,(void *)&dw2);
if(result!=0)
{
printf("unable to create t2 thread\n");
return EXIT_FAILURE;
}

result=pthread_create(&t3,NULL,do_something,(void *)&dw3);
if(result!=0)
{
printf("unable to create t3 thread\n");
return -1;
}

pthread_join(t1,NULL);
pthread_join(t2,NULL);
pthread_join(t3,NULL);
pthread_mutex_destroy(&mutex);
return 0;
}
