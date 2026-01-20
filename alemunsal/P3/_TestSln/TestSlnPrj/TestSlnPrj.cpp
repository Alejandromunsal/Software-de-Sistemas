#include "TestSlnPrj.h"

int main(int argc, char* argv[], char* envp[])
{
	setlocale(LC_ALL, "Spanish");

	if (argc < 3)
	{
		printf("Error: Debe indicar uvus, nroDePractica, rutaDeMSBuild\n"
			"\nPor favor, pulse la tecla ENTRAR para terminar ...\n");
		(void)getchar();
		return 1;
	}
	bool modoTest = false;
	if (argc > 4)
	{
		modoTest = CompareStringA(LOCALE_SYSTEM_DEFAULT, LINGUISTIC_IGNORECASE,
			argv[4], strlen(argv[4]), "test", sizeof("test")) == CSTR_EQUAL; //cambiar sizeof(arv[4]) por strlen
	}
	ss::Dbg dbg(true);
	int nroPractica = atoi(argv[2]);//(int) argv[2]; //El casting no funciona bien. Estamos haciendo un casting a un puntero.
	int res;
	if (dbg.CompruebaSolucion(argv[1], nroPractica, argv[3], modoTest)) //cambiar argv[2]
	{
		// CompruebaSolucion devolvió 0
		printf("Solución compilada correctamente\n");
		res = 0;
	}
	else
	{
		printf("Solución incorrecta\n");
		res = 1;
	}

	printf("\nPor favor, pulse la tecla ENTRAR para terminar ...\n");
	(void)getchar();  // printf y getchar=> necesitan #include <stdio.h>
	return res;
}











//// Un experimento con estructuras y uniones
//struct {
//	int entero;
//	char car;
//} vEstructura = { 256, 1 }; // Define + inicializa la estructura
//union {
//	int entero;
//	char car;
//}  vUnion = { 256 }; // Define + inicializa la unión

//vUnion.car = 1;
//printf("Estructura: %d Tam: %d\n", 
//	vEstructura.entero, sizeof(vEstructura));
//printf("Union: %d Tam: %d\n", 
//	vUnion.entero, sizeof(vUnion));

//ss::Dbg dbg(true);
//dbg.CronoInicio();
//Sleep(1200); // Espera 1.2 segundos
//dbg.CronoFin();
//dbg.Print("Tiempo transcurrido: %f segundos\n", dbg.CronoSegs);
//
//path ruta(argv[0]);  // NO comentar esta línea