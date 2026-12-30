#include<stdio.h>
#include<pthread.h>

void * sam(void *ptr)
{
for(int i=1001;i<=1050;++i)printf("%d  ",i);
return NULL;
}

int main()
{
pthread_t user_thread;
int result;
//pthread_create returns 0 if thread gets created else return 1
result=pthread_create(&user_thread,NULL,sam,NULL);
if(result==0)
{
printf("User thread is created\n");
}
else
{
printf("User thread is not created\n");
return 0;
}
for(int i=1;i<=50;++i)printf("%d  ",i);
// we will put the main thread in waiting mode till the 
// user thread is not complete 
pthread_join(user_thread,NULL);
printf("main fuction is about to end\n");
return 0;
}
