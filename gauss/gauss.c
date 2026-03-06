#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <locale.h>

typedef struct {
    int rows, columns;
    int **data;
} Matrix;

void hello(){
    setlocale(LC_ALL, "Portuguese");
    printf("*************************************************\n");
    printf("*Bem-Vindo ao algoritmo de eliminacao de Gauss*\n");
    printf("*************************************************\n"); 
}

int askMatrixSize(){
    setlocale(LC_ALL, "Portuguese");
    int size;   
    printf("\n\nPara que o algoritmo funcione a matriz deve ser quadrada.");
    
    do {
        printf("\nDigite a quantidade de linhas que sua matriz tera: ");
        scanf("%d", &size);

        if (size <= 0) {
            printf("Erro: o tamanho da matriz deve ser maior que zero. Tente novamente.\n");
        }
    } while (size <= 0);
    
    return size;
}

Matrix createMatrix(int size){
    Matrix *m;
    int i, j;

    m = malloc(sizeof(Matrix));
    m->data = malloc(size * sizeof(int *));
    m->rows = size;
    m->columns = size;

    for (i=0; i < size; i++){
        m->data[i] = malloc(size * sizeof(int));
        for(j=0; j < size; j++){
            printf("Digite um numero: ");
            scanf("%d", &m->data[i][j]);
        }
        printf("\n");
    }

    return *m;
}

void showMatrix(Matrix *m){
    int i, j;

    for (i=0; i < m->rows; i++){
        for(j=0; j < m->columns; j++){
            printf(" %d ", m->data[i][j]);
        }
        printf("\n");
    } 
}

Matrix subMatrix(Matrix *m, int col){
    Matrix *sub;
    int newSize = m->rows - 1;
    int i, j, ci, cj;

    sub = malloc(sizeof(Matrix));
    sub->data = malloc(newSize * sizeof(int *));
    sub->rows = newSize;
    sub->columns = newSize;

    ci = 0;
    for(i = 1; i <= newSize; i++){
        sub->data[ci] = malloc(newSize * sizeof(int));
        cj = 0;
        for(j = 0; j < m->columns; j++){
            if(j == col){
                continue;
            } 
            sub->data[ci][cj] = m->data[i][j];
            cj++;
        }
        ci++;
    }

    return *sub;
}

float findDet(Matrix *m){
    int j;
    float result = 0;

    if (m->rows == 1){
         return m->data[0][0];
    }

    for(j=0; j < m->columns; j++){
        int signal = (j % 2 ==0) ? 1 : -1; 
        Matrix sub = subMatrix(m, j);
        result += m->data[0][j] * signal * findDet(&sub);
    }
    return result;
}

void findPivot(Matrix *m, int k){

    float bigger = m->data[k][k];
    int maxRow = k;
    int i;

    for(i = k; i < m->rows; i++){
        if(abs(m->data[i][k]) > bigger){
            bigger = abs(m->data[i][k]);
            maxRow = i;
        }
    }   

    int *temp = m->data[k];
    m->data[k] = m->data[maxRow];
    m->data[maxRow] = temp;
}

void gaussElimination(Matrix *m){
    int k, i, j;
    float fator;

    for(k = 0; k < m->rows - 1; k++){
        //findPivot(m, k);
        for(i = k+1; i < m->rows; i++){
            fator = (float)m->data[i][k] / m->data[k][k];
            printf("\nL%d = L%d - %.2f * L%d", i+1, i+1, fator, k+1);
            for(j = k; j < m->columns; j++){
                m->data[i][j] = m->data[i][j] - fator * m->data[k][j];
            }
        }
    }
}

int main(){
    hello();
    Matrix m = createMatrix(askMatrixSize()); 
    showMatrix(&m);

    if ( findDet(&m) == 0){
        printf("\n\nO DETERMINANTE DA MATRIZ EH 0, PORTANTO NAO SERA POSSIVEL ESCALONAR A MATRIZ");
        printf("\n\nVISTO QUE O SISTEMA EH INDETERMINADO/IMPOSSIVEL, OU SEJA, TERA INFINITAS SOLUCOES OU NAO TERA NENHUMA. ");
    }else{
        gaussElimination(&m);
        printf("\nMATRIZ ESCALONADA \n");
        showMatrix(&m);
    }

    printf("\n\n             Author: Ronaldo Tavares Cano.");
    printf("\n***********************FIM*************************");
    return 0;
}