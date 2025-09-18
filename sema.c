#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/wait.h>



typedef struct sem_and_data{
	
	sem_t* sem;
	int* glob;

}sem_and_data;


void* func(void* arg){

	sem_and_data* obj = (sem_and_data*)arg;

	sem_wait(obj->sem);

	for(int i=0; i<40; i++){
	
		(*(obj->glob))++;
		printf("%d\n", *(obj->glob));
	}
	
	sem_post(obj->sem);
	
	return NULL;
}


int main(){

	/*
	int fd = shm_open("/my_shm", O_CREAT | O_RDWR , 0664);
	if(fd==-1){
		perror("err");
		return 1;
	}
	
	ftruncate(fd, 4096);
	*/
	
	void* shm_mem = mmap(NULL, 4096, PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0);
	
	if(shm_mem == MAP_FAILED){
		perror("err");
		//close(fd);
		return 2;
	}
	
	sem_and_data* obj= (sem_and_data*)calloc(1,sizeof(sem_and_data));
	
	
	obj->sem=(sem_t*)shm_mem;
	obj->glob=(int*)(shm_mem+sizeof(sem_t));
	
	sem_init(obj->sem,1,1);
	*(obj->glob)=0;
	
	
	
	/*
	sem = (sem_t*)shm_mem;
	glob = (int*)(shm_mem+sizeof(sem_t));
	
	sem_init(sem, 1, 1);
	*glob=0;
	*/
	
	
	int id = fork();
	
	if(id==-1){
		printf("fork failed\n");
	}
	
	else if(id==0){
		pthread_t threads[20];
	
		for(int i=0; i<20; i++){
			pthread_create(&threads[i], NULL, &func, obj);
		}
		
		for(int i=0; i<20; i++){
			pthread_join(threads[i], NULL);
		}
	}
	else{
	
		pthread_t threads[20];
	
		for(int i=0; i<20; i++){
			pthread_create(&threads[i], NULL, &func, obj);
		}
		
		for(int i=0; i<20; i++){
			pthread_join(threads[i], NULL);
		}
	
	}
	
	wait(NULL);
	
	
	sem_destroy(obj->sem);
	
	munmap(shm_mem,4096);
	
	free(obj);
	obj=NULL;
	//shm_unlink("/my_shm");
	
	//close(fd);
	
	
	
	return 0;
}












/*
just highlighting the diff

shm_open is backed by dev
open is backed by disk

*/





/*

for named semaphore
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
*/


