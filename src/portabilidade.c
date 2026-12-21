#include "portabilidade.h"
#include <locale.h>

#ifdef _WIN32
#include <windows.h>
int substituir_arquivo(const char *origem, const char *destino)
{
    return MoveFileExA(origem, destino, MOVEFILE_REPLACE_EXISTING) != 0;
}
#endif

void inicializar_terminal(void)
{
    setlocale(LC_ALL, "");
#ifdef _WIN32
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
#endif
}
