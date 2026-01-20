// Uso de _CRT_SECURE_NO_WARNINGS. Ver https://t.ly/aZuv  
#include "boost/filesystem.hpp"
#include "alemunsal.h"

using namespace std;
using namespace boost::filesystem;


int main(int argc, char* argv[], char* envp[])
{
	// Necesario para imprimir caracteres específicos del español
	setlocale(LC_ALL, "Spanish"); // Necesita #include <locale.h>


	//->aquí va el código inicial de la práctica
	printf("Nombre del programa: %s\n", argv[0]);
	printf("\nVersion estilo C (char *):\n");

	// LLamo a una funcion que devuelve una matriz con las partes de argv[0]
	//partesRutaC_t* componentes = DescomponeRutaCMal(argv[0]);

	//Realizar lo mismo que cout pero con print
	/*int i = 0;
	while ((*componentes)[i][0] != '\0') {
		printf("%s     ", (*componentes)[i]);
		i++;
	}*/

	
	//Reservamos la memoria y llamamos a la funcion
	int nroComponentes = 0;
	partesRutaC_t componentes;
	DescomponeRutaCv2(argv[0], componentes, nroComponentes);
	printf("\nLa ruta tiene %d componentes: \n", nroComponentes);

	/*partesRutaC_t componentes;
	DescomponeRutaCv2(argv[0], componentes);*/

	for (size_t i = 0; componentes[i][0] != 0; i++)
	{
		cout << componentes[i] << "    ";
		ComePila();
	}


	printf("\n\nVersion estilo C++ (vectores de string):\n");
	vector<string> componentes2 = DescomponeRutaCpp(argv[0]);
	for (size_t i = 0; i < componentes2.size(); i++)
	{
		cout << componentes2[i] << "    ";
		//ComePila();
	}


	// Iterators (C++98)
	printf("\n\nVersion estilo C++ (acceso con iteradores):\n");
	for (vector<string>::iterator pIt = componentes2.begin(); pIt != componentes2.end(); pIt++)
	{
		cout << *pIt << "    ";
	}
	cout << endl;


	// Iterators + foreach (C++11) + auto (C++11)
	printf("\nVersion estilo C++ (acceso con iteradores-foreach):\n");
	for (auto item : componentes2)
	{
		cout << item << "    ";
	}
	cout << endl;


	// Version usando Boost/Filesystem
	printf("\nVersion estilo C++ usando la biblioteca boost/filesystem:\n");
	path ruta(argv[0]);
	cout << "Ruta completa: " << ruta << endl;
	for (auto item : ruta) {
		cout << item.string() << "    ";
	}
	cout << endl;



	//Hay que poner el printf despues del bucle para que guarde el nroComponentes
	cout << endl;

	//Print para cerrar el programa
	printf("\nPor favor, pulse la tecla ENTRAR para terminar ...\n");
	(void)getchar();  // printf y getchar=> necesitan #include <stdio.h>
	return 0;
}
