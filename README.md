# Init-task — gerenciador de tarefas em C

Projeto acadêmico de Programação de Computadores (UFPel), desenvolvido por Lúcio Vagner Carvalho Souza e Carlos Henrique Leite Bianchin.

Aplicação de terminal para criar tarefas, consultar a lista, modificar prioridades, marcar como concluída, excluir e persistir os registros em arquivo binário. As tarefas mais recentes aparecem primeiro; a lista simplesmente encadeada é liberada ao encerrar.

## Compilação

Com GCC ou outro compilador C11 e GNU Make:

```sh
make
./init-task
make test
```

No Windows, use GCC/MinGW e GNU Make via MSYS2 e execute `./init-task.exe`. A implementação usa APIs próprias do sistema para UTF-8 e substituição do arquivo. A compilação Windows requer validação no ambiente de destino.

## Organização

- `src/main.c`: menu e entrada de dados.
- `src/tarefas.c`, `src/tarefas.h`: lista encadeada, CRUD e persistência.
- `src/portabilidade.c`: integração com o terminal.
- `tests/test_tarefas.c`: testes de operações, ordem, continuidade dos IDs e arquivo truncado.

A aplicação grava `save.bin` no diretório de execução, não na pasta de código. O formato original (registros binários da struct Tarefa) foi preservado para compatibilidade com arquivos da mesma representação C; não é um formato de intercâmbio entre arquiteturas/ABIs. Arquivo inválido não é sobrescrito. Os binários e a amostra legada em `src/` não são necessários para compilar.
