#ifndef TAREFAS_H
#define TAREFAS_H

typedef struct {
    int dia, mes, ano;
} Data;

typedef struct {
    int id;
    char titulo[50];
    int prioridade;
    int concluido;
    Data prazo;
} Tarefa;

typedef struct No {
    Tarefa info;
    struct No *prox;
} No;

extern const char *const nome_prioridade[5];
No *buscar(No *lista, int id);
int inserir(No **lista, const Tarefa *tarefa);
int remover(No **lista, int id);
void liberar(No **lista);
int carregar(No **lista, int *prox_id, const char *arquivo);
int salvar(const No *lista, const char *arquivo);

#endif
