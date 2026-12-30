#include<stdio.h>
#include<unistd.h>
int main()
{
setvbuf(stdout,NULL,_IONBF,0);
printf("cool");
sleep(5);
printf("great");
return 0;
}
