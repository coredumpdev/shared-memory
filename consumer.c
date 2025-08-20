#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/shm.h>
#include <sys/ipc.h>
#include <string.h>
#include <semaphore.h>
#include <fcntl.h>

#define SHM_SIZE 1024
#define SEM_MUTEX_NAME "/sem_mutex"
#define SEM_EMPTY_NAME "/sem_empty"
#define SEM_FULL_NAME "/sem_full"

typedef struct {
    char data[100];
    int count;
    int in;
    int out;
    char buffer[10][100];
} shared_data;

int main() {
    key_t key;
    int shmid;
    shared_data *shared_mem;
    
    sem_t *mutex = sem_open(SEM_MUTEX_NAME, 0);
    sem_t *empty = sem_open(SEM_EMPTY_NAME, 0);
    sem_t *full = sem_open(SEM_FULL_NAME, 0);
    
    if (mutex == SEM_FAILED || empty == SEM_FAILED || full == SEM_FAILED) {
        perror("Semaphore açılamadı");
        exit(1);
    }
    
    key = ftok("shmfile", 65);
    if (key == -1) {
        perror("ftok hatası");
        exit(1);
    }
    
    shmid = shmget(key, sizeof(shared_data), 0666);
    if (shmid == -1) {
        perror("shmget hatası - Producer'ı önce çalıştırın");
        exit(1);
    }
    
    shared_mem = (shared_data*) shmat(shmid, NULL, 0);
    if (shared_mem == (shared_data*) -1) {
        perror("shmat hatası");
        exit(1);
    }
    
    printf("Consumer başlatıldı. Veri tüketiliyor...\n");
    
    for (int i = 0; i < 20; i++) {
        char message[100];
        
        sem_wait(full);
        
        sem_wait(mutex);
        
        strcpy(message, shared_mem->buffer[shared_mem->out]);
        printf("Tüketildi: %s\n", message);
        
        shared_mem->out = (shared_mem->out + 1) % 10;
        shared_mem->count--;
        
        sem_post(mutex);
        
        sem_post(empty);
        
        sleep(2);
    }
    
    printf("Consumer tamamlandı.\n");
    
    shmdt(shared_mem);
    
    shmctl(shmid, IPC_RMID, NULL);
    
    sem_close(mutex);
    sem_close(empty);
    sem_close(full);
    sem_unlink(SEM_MUTEX_NAME);
    sem_unlink(SEM_EMPTY_NAME);
    sem_unlink(SEM_FULL_NAME);
    
    return 0;
}