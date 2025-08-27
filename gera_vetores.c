#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 1000
#define LOG

int main(int argc, char * argv[]){
    float *vetor1, *vetor2; // vetores que serão gerados
    long int N; // qtd de elementos dos vetores
    float elem; 
    double prodint = 0;// valor gerado para incluir nos vetores
    int fator = 1; // fator multiplicador para gerar números negativos
    FILE * descritorArquivo; // descritor do arquivo de saída
    size_t ret; // retorno da função de escrita no arquivo de saída

    if (argc < 3)
    {
        fprintf(stderr, "Digite: %s <dimensão> <nome do arquivo de saída>\n", argv[0]);
        return 1;
    }

    N = atoi(argv[1]);

    // aloca memoria para os vetores
    vetor1 = (float*)malloc(sizeof(float) * N); 
    vetor2 = (float*)malloc(sizeof(float) * N);
    if(!vetor1 || !vetor2){
        fprintf(stderr, "Erro de alocação da memória dos vetores\n");
        return 2;
    }

    // preenche o vetor com valores float aleatorios
    srand(time(NULL));

    for (long int i = 0; i < N; i++)
    {
        elem = (rand() % MAX)/3.0 * fator;
        vetor1[i] = elem;
        fator*=-1;
    }

    fator = 1;
    for (long int i = 0; i < N; i++)
    {
        elem = (rand() % MAX)/3.0 * fator;
        vetor2[i] = elem;
        fator*=-1;
    }

    // calcula prod interno
    for (long int i = 0; i < N; i++)
    {   
        double parcial = vetor1[i]*vetor2[i];
        prodint += parcial;
       // printf("v1[%ld]=%f, v2[%ld]=%f, prod=%f\n", i, vetor1[i], i, vetor2[i], parcial);
    }
    
    // imprimir na saida padrao os vetores gerados

    #ifdef LOG
    fprintf(stdout, "%ld\n", N);
    // vetor 1
    
    for (long int i = 0; i < N; i++)
    {
        fprintf(stdout, "%f ", vetor1[i]);
    }
    fprintf(stdout, "\n");
    // vetor 2
    for (long int i = 0; i < N; i++)
    {
        fprintf(stdout, "%f ", vetor2[i]);
    }
    fprintf(stdout, "\n");

    // prod interno resultado
    fprintf(stdout, "%f\n", prodint);
    #endif

    // escreve o vetor no arquivo
    // abre o arquivo para escrita binária
    descritorArquivo = fopen(argv[2], "wb");
    if(!descritorArquivo){
        fprintf(stderr, "Erro de abertura do arquivo\n");
        return 3;
    }
   
    // escreve a dimensao
    ret = fwrite(&N, sizeof(long int), 1, descritorArquivo);
    
    // vetor 1
    // escreve os elementos do vetor
    ret = fwrite(vetor1, sizeof(float), N, descritorArquivo);
    if(ret < N){
        fprintf(stderr, "Erro de escrita no arquivo\n");
        return 4;
    }
    
    // vetor 2
    // escreve os elementos do vetor
    ret = fwrite(vetor2, sizeof(float), N, descritorArquivo);
    if(ret < N){
        fprintf(stderr, "Erro de escrita no arquivo\n");
        return 4;
    }

    // escreve o prod interno
    ret = fwrite(&prodint, sizeof(double), 1, descritorArquivo);
    
    // finaliza o uso das variaveis 
    fclose(descritorArquivo);
    free(vetor1);
    free(vetor2);
    return 0;
    
}