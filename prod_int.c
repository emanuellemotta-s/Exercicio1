#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>
#include <windows.h>
#include <math.h>

float *vetor1, *vetor2;

typedef struct{
    long int N;
    short int nthreads;
    short int id;
} t_args;

void *ProdInterno (void *args){
    t_args *arg = (t_args*) args;
    int ini, fim, fatia;
    double prodint = 0, *ret;

    fatia = arg->N / arg->nthreads;
    ini = arg->id*fatia;
    fim = ini + fatia;
    if(arg->id == (arg->nthreads-1)) fim = arg->N;

    // prod interno
    for (long int i = ini; i < fim; i++)
    {   
        double parcial = vetor1[i]*vetor2[i];
        prodint += parcial;
    }

    ret = (double*)malloc(sizeof(double));
    if(ret!=NULL) *ret = prodint;
    else printf("--ERRO: malloc() thread\n");
    pthread_exit((void*) ret);
}

// principal
int main( int argc, char *argv[]){

    long int N;
    short int nthreads;
    FILE *arq;
    size_t ret;
    double prodint_ori;
    double prodint_global;
    double *prodint_retorno_threads;

    pthread_t *tid_sistema;

    if(argc<3) {printf("Use: %s <arquivo de entrada> <numero de threads>\n", argv[0]); exit(-1);}

    arq = fopen(argv[1], "rb");
    if(arq==NULL) {printf("ERRO: fopen()\n"); exit(-1);}

    ret = fread(&N, sizeof(long int), 1, arq);
    if(!ret){
        fprintf(stderr, "Erro de leitura das dimensoes da matriz arquivo\n");
        return 3;
    }

    vetor1 = (float*) malloc(sizeof(float)*N);
    vetor2 = (float*) malloc(sizeof(float)*N);
    if (vetor1==NULL||vetor2==NULL){printf("erro: malloc()\n"); exit(-1);}
    ret = fread(vetor1, sizeof(float), N, arq);
    if(ret<N){
        fprintf(stderr, "Erro de leitura dos elementos do vetor 1\n");
        return 4;
    }

    ret = fread(vetor2, sizeof(float), N, arq);
    if(ret<N){
        fprintf(stderr, "Erro de leitura dos elementos do vetor 2\n");
        return 5;
    }

    nthreads = atoi(argv[2]);
    if(nthreads>N) nthreads = N;

    tid_sistema = (pthread_t *) malloc(sizeof(pthread_t) * nthreads);
    if(tid_sistema==NULL){printf("ERRO: malloc()\n"); exit(-1);}

    LARGE_INTEGER freq, start, end;

    QueryPerformanceFrequency(&freq);

    QueryPerformanceCounter(&start);
    
    for (long int i = 0; i < nthreads; i++)
    {
        t_args *args;
        args = (t_args*)malloc(sizeof(t_args));
        if(args==NULL){
            printf("ERRO: malloc argumentos\n"); exit(-1);
        }
        args->N = N;
        args->nthreads = nthreads;
        args->id = i;
        if(pthread_create(&tid_sistema[i], NULL, ProdInterno, (void*) args)){
            printf("ERRO: pthread_create()\n");
            exit(-1);
        }
    }

    prodint_global=0;
    for (long int i = 0; i < nthreads; i++)
    {
        if (pthread_join(tid_sistema[i], (void *) &prodint_retorno_threads))
        {
            printf("Erro: pthread_join()\n"); 
            exit(-1);
        }
        prodint_global += *prodint_retorno_threads;
        free(prodint_retorno_threads);
        
    }

    QueryPerformanceCounter(&end);

    double tempo = (double)(end.QuadPart - start.QuadPart)/(double)freq.QuadPart;
    printf("\n");
    printf("produto interno concorrente= %.26f\n", prodint_global);
    
    ret = fread(&prodint_ori, sizeof(double), 1, arq);
    printf("\nProduto interno original= %.26f\n", prodint_ori);

    printf("\nVariacao relativa= %.26f\n", fabs((prodint_ori-prodint_global)/prodint_ori));
    printf("Tempo concorrente= %6f segundos\n", tempo);

    free(vetor1);
    free(vetor2);
    free(tid_sistema);
    fclose(arq);
    return 0;
    
    

    
    
}