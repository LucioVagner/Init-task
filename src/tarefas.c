#include "tarefas.h"
#include "portabilidade.h"
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

const char *const nome_prioridade[5] = {
    "Indefinido", "Urgente", "Importante", "Intermediário", "Não importante"
};

No *buscar(No *lista, int id)
{
    while (lista && lista->info.id != id)
        lista = lista->prox;
    return lista;
}

int inserir(No **lista, const Tarefa *tarefa)
{
    No *novo = malloc(sizeof *novo);
    if (!novo)
        return 0;
    novo->info = *tarefa;
    novo->prox = *lista;
    *lista = novo;
    return 1;
}

int remover(No **lista, int id)
{
    while (*lista && (*lista)->info.id != id)
        lista = &(*lista)->prox;
    if (!*lista)
        return 0;
    No *removido = *lista;
    *lista = removido->prox;
    free(removido);
    return 1;
}

void liberar(No **lista)
{
    while (*lista) {
        No *atual = *lista;
        *lista = atual->prox;
        free(atual);
    }
}

int carregar(No **lista, int *prox_id, const char *arquivo)
{
    FILE *fp = fopen(arquivo, "rb");
    if (!fp)
        return errno == ENOENT;
    No *nova = NULL, **cauda = &nova;
    int id = 1;
    Tarefa tarefa;
    size_t lidos;
    while ((lidos = fread(&tarefa, 1, sizeof tarefa, fp)) == sizeof tarefa) {
        if (tarefa.id < 1 || tarefa.id == INT_MAX || buscar(nova, tarefa.id) ||
            tarefa.prioridade < 1 || tarefa.prioridade > 4 ||
            tarefa.concluido < 0 || tarefa.concluido > 1 ||
            !memchr(tarefa.titulo, '\0', sizeof tarefa.titulo))
            goto erro;
        tarefa.titulo[strcspn(tarefa.titulo, "\r\n")] = '\0';
        if (!inserir(cauda, &tarefa))
            goto erro;
        cauda = &(*cauda)->prox;
        if (tarefa.id >= id)
            id = tarefa.id + 1;
    }
    if (lidos != 0 || ferror(fp))
        goto erro;
    fclose(fp);
    liberar(lista);
    *lista = nova;
    *prox_id = id;
    return 1;
erro:
    fclose(fp);
    liberar(&nova);
    return 0;
}

int salvar(const No *lista, const char *arquivo)
{
    /* Preserva o formato binário original, sem gravar os ponteiros da lista. */
    size_t tamanho = strlen(arquivo) + sizeof ".tmp";
    char *temp = malloc(tamanho);
    if (!temp)
        return 0;
    snprintf(temp, tamanho, "%s.tmp", arquivo);
    FILE *fp = fopen(temp, "wb");
    if (!fp) {
        free(temp);
        return 0;
    }
    int ok = 1;
    for (; lista; lista = lista->prox) {
        if (fwrite(&lista->info, sizeof lista->info, 1, fp) != 1) {
            ok = 0;
            break;
        }
    }
    if (fclose(fp) != 0)
        ok = 0;
#ifdef _WIN32
    if (ok) {
        /* A substituição atômica no Windows requer MoveFileExA. */
        ok = substituir_arquivo(temp, arquivo);
    }
#else
    if (ok && rename(temp, arquivo) != 0)
        ok = 0;
#endif
    if (!ok)
        remove(temp);
    free(temp);
    return ok;
}
