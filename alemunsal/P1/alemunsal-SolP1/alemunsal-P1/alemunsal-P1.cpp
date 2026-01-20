// Uso de _CRT_SECURE_NO_WARNINGS. Ver https://t.ly/aZuv  
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>
#include <iostream>
#include "Dbg.h"



using namespace std;
void LeeFabricanteCPU(char fabricante[], int tamfabricante);
void LeeModeloCPU(char modelo[], int tamModelo);



int main(int argc, char* argv[], char* envp[])
{
	// Necesario para imprimir caracteres específicos del español
	setlocale(LC_ALL, "Spanish"); // Necesita #include <locale.h>


	//->aquí va el código inicial de la práctica
	
	
	char variable[3 * 4 + 1];
	LeeFabricanteCPU(variable, sizeof(variable));
	printf("Fabricante CPU: %s \n", variable);

	char variable2[3 * 16 + 1];
	LeeModeloCPU(variable2, sizeof(variable2));
	printf("Modelo de CPU: %s \n", variable2);

	//Print Dbg
	ss::Dbg::Print("\nPor favor, pulse una tecla para terminar %s...\n", __FUNCTION__);


	//Ahora usamos cout en vez de printf
	cout << "\nPor favor, pulse la tecla ENTRAR para terminar ...\n";
	(void)getchar();  // printf y getchar=> necesitan #include <stdio.h>
	return 0;
}
