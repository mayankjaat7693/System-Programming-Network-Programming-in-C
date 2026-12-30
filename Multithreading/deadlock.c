#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<pthread.h>

struct data_wrapper
{
pthread_mutex_t *mtx1;
pthread_mutex_t *mtx2;
};

void * process_A(void *ptr)
{
struct data_wrapper *p;
p=(struct data_wrapper *)ptr;
int result;
printf("Try to acquire lock for Mutex A\n");
result=pthread_mutex_lock(p->mtx1);
if(result!=0)
{
printf("Unable to acquire lock for mutex A\n");
}
printf("Process A is going to sleep mode for 5 seconds\n");
sleep(5);
printf("Now I will try to acquire lock for Mutex B\n");
result=pthread_mutex_lock(p->mtx2);
if(result!=0)
{
printf("Unable to acquire lock for mutex B\n");
exit(-1);
}
result=pthread_mutex_unlock(p->mtx2);
if(result!=0)
{
printf("Unable to release lock of mutex B\n");
exit(-1);
}
result=pthread_mutex_unlock(p->mtx1);
if(result!=0)
{
printf("Unable to release lock of mutex A\n");
exit(-1);
}
return NULL;
}

void * process_B(void *ptr)
{
struct data_wrapper *p;
p=(struct data_wrapper*)ptr;
int result;
printf("Try to acquire lock for mutex B\n");
result=pthread_mutex_lock(p->mtx2);
if(result!=0)
{
printf("Unable to acquire lock for mutex B\n");
exit(-1);
}
printf("Process B is going to sleep mode for 5seconds\n");
sleep(5);
printf("Now I will try to acquire lock for mutex A\n");
result=pthread_mutex_lock(p->mtx1);
if(result!=0)
{
printf("Unable to acquire lock for mutex A\n");
exit(-1);
}
result=pthread_mutex_unlock(p->mtx1);
if(result!=0)
{
printf("Unable to release lock of mutex A\n");
exit(-1);
}
result=pthread_mutex_unlock(p->mtx2);
if(result!=0)
{
printf("Unable to release lock of mutex B\n");
exit(-1);
}

return NULL;
}

int main()
{
struct data_wrapper dw1;
pthread_mutex_t mutex1;
pthread_mutex_t mutex2;
pthread_t t1,t2;
int result;

result=pthread_mutex_init(&mutex1,NULL);
if(result!=0)
{
printf("Unable to create mutex 1\n");
exit(-1);
}

result=pthread_mutex_init(&mutex2,NULL);
if(result!=0)
{
printf("Unable to create mutex 2\n");
exit(-1);
}

dw1.mtx1=&mutex1;
dw1.mtx2=&mutex2;

result=pthread_create(&t1,NULL,process_A,(void*)&dw1);
if(result!=0)
{
printf("Unable to create t1 thread\n");
exit(-1);
}

result=pthread_create(&t2,NULL,process_B,(void *)&dw1);
if(result!=0)
{
printf("Unable to create t2 thread\n");
exit(-1);
}

pthread_join(t1,NULL);
pthread_join(t2,NULL);
pthread_mutex_destroy(&mutex1);
pthread_mutex_destroy(&mutex2);
return 0;
}



