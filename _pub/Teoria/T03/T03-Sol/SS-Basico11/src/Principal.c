#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <conio.h>
#include <locale.h>
#include <string.h>

// Defines locales
// Variables globales/estáticas
// Prototipos

int main(int argc, char *argv[])
{
	// Locales aquí
	
	setlocale(LC_ALL, "Spanish"); // Previo





	printf("\nPulse una tecla para terminar\n");  //Solo para depurar. Quitar si no es necesario
	_getch();
	return 0;
}