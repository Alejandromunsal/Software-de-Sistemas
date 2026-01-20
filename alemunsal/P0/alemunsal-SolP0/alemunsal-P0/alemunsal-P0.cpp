// Uso de _CRT_SECURE_NO_WARNINGS. Ver https://t.ly/aZuv  
#define _CRT_SECURE_NO_WARNINGS

// SetLocale y otras funciones estan en los archivos *.h
#include <stdio.h>
#include <locale.h>

//Hay que definirlo antes de que se use. Solo se puede definir una vez
static void HolaMundo_ComoC() {
	printf("\nHola mundo, desde C/C++\n");
}

int main(int argc, char* argv[], char* envp[])
{
	// Necesario para imprimir caracteres específicos del español
	setlocale(LC_ALL, "Spanish"); // Necesita #include <locale.h>

	HolaMundo_ComoC(); //Aqui se declara
	
	//HolaMundo_ComoC(); //Podemos declararlos tantas veces como queramos
	//HolaMundo_ComoC();
	//HolaMundo_ComoC();
	//HolaMundo_ComoC();
	//HolaMundo_ComoC();

	printf("\nPor favor, pulse la tecla ENTRAR para terminar ...\n");
	(void)getchar();  // printf y getchar=> necesitan #include <stdio.h>
	return 0;
}
