#ifndef PORTABILIDADE_H
#define PORTABILIDADE_H

#ifdef _WIN32
int substituir_arquivo(const char *origem, const char *destino);
#endif
void inicializar_terminal(void);

#endif
