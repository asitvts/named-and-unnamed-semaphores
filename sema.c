#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>
#include <fcntl.h>


/*
int fd = shm_open("/my_shm", O_CREAT | O_RDWR, 0666);
int fd2 = open("/tmp/myfile.txt", O_CREAT | O_RDWR, 0644);
*/


#define PATH "/mysem"

int glob=0;
sem_t* sem;

void* func(void* arg){

	
	sem_wait(sem);
	for(int i=0; i<20; i++){
		glob++;
		printf("%d\n",glob);
	}
	usleep(100000);
	sem_post(sem);
	
	return NULL;
	
}


int main(){
	
	sem = sem_open(PATH, O_CREAT , 0644, 1);
	
	if(sem == SEM_FAILED){
		perror("err:");
		return 1;
	}
	
	pthread_t threads[20];
	
	
	for(int i=0; i<20; i++){
		if(pthread_create(&threads[i], NULL, &func, NULL)!=0){
			printf("error creatign thread %d \n", i);
		}
	}
	
	
	for(int i=0; i<20; i++){
		if(pthread_join(threads[i], NULL)!=0){
			printf("error joining thread %d \n", i);
		}
	}
	
	
	if(sem_close(sem)<0){
		perror("err");
	}
	
	sem_unlink(PATH);

	return 0;
}
