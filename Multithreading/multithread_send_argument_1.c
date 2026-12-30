#include<stdio.h>
#include<pthread.h>

void * sam(void *ptr)
{
int *p;
p=(int *)ptr;
printf("%d\n",*p);
return NULL;
}

int main()
{
pthread_t user_thread[5];
int num,status;
int number[5];
num=101;
for(int i=0;i<=4;++i)
{
number[i]=num;
status=pthread_create(&user_thread[i],NULL,sam,(void *)&number[i]);
if(status==1)
{
printf("%d thread is not create\n",i);
return 0;
}
++num;
}
for(int i=0;i<=4;++i)pthread_join(user_thread[i],NULL);
return 0;
}
