#include "tarefas.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
    const char *path = "build/test-save.bin";
    No *lista = NULL;
    int proximo = 1;
    Tarefa primeira = {1, "Primeira", 1, 0, {1, 1, 2026}};
    Tarefa segunda = {2, "Segunda", 4, 0, {2, 1, 2026}};
    assert(inserir(&lista, &primeira));
    assert(inserir(&lista, &segunda));
    assert(buscar(lista, 1) != lista);
    buscar(lista, 1)->info.prioridade = 4;
    buscar(lista, 1)->info.concluido = 1;
    assert(salvar(lista, path));
    liberar(&lista);
    assert(carregar(&lista, &proximo, path));
    assert(proximo == 3 && lista->info.id == 2 && lista->prox->info.id == 1);
    assert(buscar(lista, 1)->info.prioridade == 4 && buscar(lista, 1)->info.concluido);
    assert(remover(&lista, 1) && !buscar(lista, 1));
    assert(!remover(&lista, 3));
    assert(remover(&lista, 2) && !lista);
    FILE *fp = fopen(path, "wb");
    assert(fp && fputc('x', fp) != EOF && fclose(fp) == 0);
    assert(!carregar(&lista, &proximo, path));
    assert(!lista);
    remove(path);
    puts("CRUD, persistência, ordem, IDs e arquivo truncado: OK");
    return 0;
}
