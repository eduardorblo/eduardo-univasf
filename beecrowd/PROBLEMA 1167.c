#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*
beecrowd | 1167
Summer Camp
By Neilor Tonin, URI  Brazil

Timelimit: 2
On July vacations, several schools in the same region decided to organize a summer camp for their students. Usually in these camps, students are divided into collective chalets  by gender and age, always with a supervisor or supervisor who, in addition to sleep ing in the cottage with the group, are also responsible for creating and executing several interesting and exciting activities for all ages. Among the many activities we can do mention of  games, excursions, Gymkhana Musical, Night competitions, etc.. On the first day of camp due to heavy rain, recreational activities were limited and the children were taken to the gymnasium. We conducted a contest and one of the activities consisted of the same group children in a circle (arranged in a counterclockwise direction) which would be removed one by one until only one child was left, which would be the winner.

At the moment the child enters the circle it receives a small token containing a number between 1 and 500. Once the circle is formed, it is counted up to the number corresponding to the token the first child holds, beginning from the child besides him or her. The child where the counting ends, should be removed from the group. The count starts again according to the number in the token the child who has just been eliminated. In order to make the game more interesting, when the number in the token is even, the counting is done clockwise, otherwise the counting is done in a counterclockwise direction.

The play was very successful and the administrator of the camp asked you to develop a program for the next event, to allow him to knows in advance which child will be the winner of each group, based on the information provided.

Input
The input contains many test cases. The first line of each input contains a single integer N (1 = N = 100), indicating the number of childrens that will participate of this game. follow N lines with two informations, the Name of the child and the Value of his token or card (1 = Value = 500) separated by a blank space, in order of appearance in the formation of the initial circle.

Note: the child Name must be less than 30 characteres, with uppercase and lowercase letters and the “_” character (no spaces allowed). The end of input is determined by the number zero (0).

Output
For each test case, one line must be printed with the message "Vencedor(a): xxxxxx" (that means Winning: xxxxxx), with one blank space after the ":" character, indicating the winner child.

*/

//FOI EMPREGADO O TAD LISTA CIRCULAR DUPLAMENTE ENCADEADA

typedef struct nodo {
    int inf;
    char nome[50];
    struct nodo *ant;
    struct nodo *prox;
} NODO;

typedef NODO *LISTA;

void cria_lista(LISTA *l) {
    *l = NULL;
}

int eh_vazia(LISTA l) {
    return (!l);
}

int tam(LISTA l) {
    if (!l) {
        return 0;
    } else {
        LISTA aux;
        int cont;
        for (cont = 1, aux = l->prox; aux != l; cont++)
            aux = aux->prox;
        return cont;
    }
}

void ins(LISTA *l, int val, char *n) {
    NODO *novo;
    int tamanho = tam(*l);
    novo = (NODO *)malloc(sizeof(NODO));
    novo->inf = val;
    strncpy(novo->nome, n, sizeof(novo->nome) - 1);
    novo->nome[sizeof(novo->nome) - 1] = '\0';

    if (*l == NULL) {
        novo->prox = novo;
        novo->ant = novo;
        *l = novo;
    } else {
        LISTA aux = *l;
        novo->prox = aux->prox;
        novo->ant = aux;
        aux->prox = novo;
        novo->prox->ant = novo;
        *l = novo;
    }
}

void retira(LISTA *l, NODO *elim) {
   

    if (*l == elim) {
        // Se o nó a ser removido é o primeiro nó da lista
        if ((*l)->prox == *l) {
            // Se há apenas um nó na lista
            free(*l);
            *l = NULL;
        } else {
            NODO *ultimo = (*l)->ant;
            ultimo->prox = (*l)->prox;
            (*l)->prox->ant = ultimo;
            *l = (*l)->prox;
            free(elim);
        }
    } else {
        // Se o nó a ser removido não é o primeiro nó da lista
        NODO *anterior = elim->ant;
        NODO *proximo = elim->prox;
        anterior->prox = proximo;
        proximo->ant = anterior;
        free(elim);
    }
}

void destruir(LISTA *l) {
    if (*l != NULL) {
        LISTA aux = *l;
        do {
            LISTA proximo = aux->prox;
            free(aux);
            aux = proximo;
        } while (aux != *l);

        *l = NULL;
    }
}

char *roda(LISTA *r) {
	
    int token = (*r)->prox->inf;
    LISTA aux = (*r)->prox; 
    LISTA aux2 = (*r)->prox;

    while (tam(*r) > 1) {
    	
    	int cont = 0;
        aux = aux2;
        

        if (token % 2 == 0) {

        printf("contagem horaria\n");
            while (cont<=token) {
                aux = aux->prox;
                printf("a conta esta em %s (%d)\n", aux->nome, cont++);
            }
            printf("o eliminado eh %s\n", aux->nome);
            
            token = aux->inf;
            aux2 = aux;
            retira(r, aux);
        } else {

        printf("contagem antihoraria\n");
            while (cont<=token) {
                aux = aux->ant;
                printf("a conta esta em %s(%d)\n", aux->nome, cont++);
            }
            printf("o eliminado eh %s\n", aux->nome);
            token = aux->inf;
            aux2 = aux;
            retira(r, aux);
        }
    }

    return strdup((*r)->nome); 
}

int main() {

    LISTA r;
    int input, token;
    char aluno[50];

while(1){

    cria_lista(&r);

    printf("insira a quantidade de participantes da brincadeira\n");
    scanf("%d", &input);
    setbuf(stdin, NULL); // Limpar o buffer do teclado

if(input==0) exit(1);

    while (input--) {
        printf("digite nome e token do participante\n");
        scanf("%s %d", aluno, &token);
        setbuf(stdin, NULL);
        ins(&r, token, aluno);
    }

	
    printf("Vencedor(a): %s\n", roda(&r));
    destruir(&r);
}
    return 0;
}

