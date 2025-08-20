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
    
    sem_t *mutex = sem_open(SEM_MUTEX_NAME, O_CREAT, 0644, 1);
    sem_t *empty = sem_open(SEM_EMPTY_NAME, O_CREAT, 0644, 10);
    sem_t *full = sem_open(SEM_FULL_NAME, O_CREAT, 0644, 0);
    
    if (mutex == SEM_FAILED || empty == SEM_FAILED || full == SEM_FAILED) {
        perror("Semaphore oluşturulamadı");
        exit(1);
    }
    
    key = ftok("shmfile", 65);
    if (key == -1) {
        perror("ftok hatası");
        exit(1);
    }
    
    shmid = shmget(key, sizeof(shared_data), 0666 | IPC_CREAT);
    if (shmid == -1) {
        perror("shmget hatası");
        exit(1);
    }
    
    shared_mem = (shared_data*) shmat(shmid, NULL, 0);
    if (shared_mem == (shared_data*) -1) {
        perror("shmat hatası");
        exit(1);
    }
    
    shared_mem->count = 0;
    shared_mem->in = 0;
    shared_mem->out = 0;
    
    printf("Producer başlatıldı. Veri üretiliyor...\n");
    
    for (int i = 0; i < 20; i++) {
        char message[100];
        snprintf(message, sizeof(message), "Mesaj %d - Producer tarafından üretildi", i + 1);
        
        sem_wait(empty);
        
        sem_wait(mutex);
        
        strcpy(shared_mem->buffer[shared_mem->in], message);
        printf("Üretildi: %s\n", message);
        
        shared_mem->in = (shared_mem->in + 1) % 10;
        shared_mem->count++;
        
        sem_post(mutex);
        
        sem_post(full);
        
        sleep(1);
    }
    
    printf("Producer tamamlandı.\n");
    
    shmdt(shared_mem);
    sem_close(mutex);
    sem_close(empty);
    sem_close(full);
    
    return 0;
}