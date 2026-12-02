#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/shm.h>
#include <sys/ipc.h>
#include <stdbool.h>
#include <semaphore.h>

#define MAX_PRIMOS 500

typedef struct {
    int arrayParejas[1000];
    int arrayPrimos[MAX_PRIMOS];
    int totalPrimos;
    sem_t semaforo;
    int indiceParejas;
    int nParejas;
} DatosCompartidos;

bool esPrimo(int a) {
    if (a < 2) return false;
    for (int i = 2; i * i <= a; i++) {
        if (a % i == 0) return false;
    }
    return true;
}

int main(int argc, char** argv) {
    if (argc < 3) {
        fprintf(stderr, "Uso: %s <nº hijos> <fichero>\n", argv[0]);
        return 1;
    }

    int hijos_total = atoi(argv[1]);
    
    FILE *f = fopen(argv[2], "r");
    if (!f) { perror("Error al abrir"); return 1; }
    
    int val, contador = 0, res;
    while ((res = fscanf(f, "%d", &val)) == 1) contador++;
    
    if (!feof(f) && res == 0) {
        fprintf(stderr, "Error: El archivo tiene letras.\n");
        fclose(f); return 1;
    }
    fclose(f);

    int shm_id = shmget(IPC_PRIVATE, sizeof(DatosCompartidos), IPC_CREAT | 0666);
    DatosCompartidos *comp = (DatosCompartidos*)shmat(shm_id, NULL, 0);
    
    comp->totalPrimos = 0;
    comp->indiceParejas = 0;
    comp->nParejas = contador / 2;
    sem_init(&(comp->semaforo), 1, 1);

    if (fork() == 0) {
        FILE *fa = fopen(argv[2], "r");
        for (int i = 0; i < contador; i++) {
            fscanf(fa, "%d", &(comp->arrayParejas[i]));
        }
        fclose(fa);
        exit(0);
    }
    wait(NULL); 

    for (int i = 0; i < hijos_total - 1; i++) {
        if (fork() == 0) {
            while (true) {
                int pActual = -1;
                
                sem_wait(&(comp->semaforo));
                if (comp->indiceParejas < comp->nParejas) {
                    pActual = comp->indiceParejas;
                    comp->indiceParejas++;
                }
                sem_post(&(comp->semaforo));

                if (pActual == -1) break; 

                int n1 = comp->arrayParejas[pActual * 2];
                int n2 = comp->arrayParejas[pActual * 2 + 1];
                int inicio = (n1 < n2) ? n1 : n2;
                int fin = (n1 > n2) ? n1 : n2;

                for (int c = inicio; c <= fin; c++) {
                    if (esPrimo(c)) {
                        sem_wait(&(comp->semaforo));
                        if (comp->totalPrimos < MAX_PRIMOS) {
                            comp->arrayPrimos[comp->totalPrimos] = c;
                            comp->totalPrimos++;
                        }
                        sem_post(&(comp->semaforo));
                    }
                }
            }
            exit(0);
        }
    }

    for (int i = 0; i < hijos_total -1 ; i++) wait(NULL);

    printf("Proceso terminado. Primos encontrados: %d\n", comp->totalPrimos);
    for(int i = 0; i < comp->totalPrimos; i++) printf("%d ", comp->arrayPrimos[i]);
    printf("\n");

    sem_destroy(&(comp->semaforo));
    shmctl(shm_id, IPC_RMID, NULL);
    return 0;
}