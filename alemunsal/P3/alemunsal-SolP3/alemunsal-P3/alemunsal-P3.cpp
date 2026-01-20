// Uso de _CRT_SECURE_NO_WARNINGS. Ver https://t.ly/aZuv  
#define _CRT_SECURE_NO_WARNINGS

#include "Debug.h"

using namespace ss;

typedef struct {
	int entero;
	char car;
} tEstructura_t;
tEstructura_t var1 = { 100, 1 };
tEstructura_t var2 = { 100, 1 };

int main(int argc, char* argv[], char* envp[])
{
	// Necesario para imprimir caracteres específicos del español
	setlocale(LC_ALL, "Spanish"); // Necesita #include <locale.h>


	//->aquí va el código inicial de la práctica
	// Un experimento con estructuras y uniones
	struct {
		int entero;
		char car;
	} vEstructura = { 256, 1 }; // Define + inicializa la estructura
	union {
		int entero;
		char car[1];
	}  vUnion = { 256 }; // Define + inicializa la unión

	//vUnion.car[0] = 1;
	printf("Estructura: %d Tam: %d\n", vEstructura.entero, sizeof(vEstructura));
	printf("Union: %d Tam: %d\n", vUnion.entero, sizeof(vUnion));

	vUnion.entero = 0x89abcdef ; // byte 0: 0xef, byte 1: 0xcd, byte 2: 0xab, byte 3: 0x89
	//vEstructura.entero = 0x89abcdef;
	//vEstructura.car = 0x30;

	//printf("vUnion.entero vale 0x%x\n", vUnion.entero);
	//int i = 0;
	//for (i = 0; i < sizeof(vUnion); i++) {
	//	printf("El valor del byte %i de vUnion.entero es: 0x%x\n", i, 
	//		(vUnion.entero >> (8 * i)) & 0xff);  // sustituir ??? por la xpresión que calcula el byte 2 de vUnion.entero 
	//}
	//printf("vEstructura.entero vale 0x%x\n", vEstructura.entero);
	//for (i = 0; i < sizeof(vEstructura.entero); i++) {
	//	printf("El valor del byte %i de vEstructura.entero es: 0x%x\n", i,
	//		(vEstructura.entero >> (8 * i)) & 0xff);  // sustituir ??? por la xpresión que calcula el byte 2 de vUnion.entero 
	//}
	//printf("vEstructura.car vale 0x%x\n", vEstructura.car);
	//for (i = 0; i < sizeof(vEstructura.car); i++) {
	//	printf("El valor del byte %i de vEstructura.car es: 0x%x\n", i,
	//		(vEstructura.car >> (8 * i)) & 0xff);  // sustituir ??? por la xpresión que calcula el byte 2 de vUnion.entero 
	//}

	printf("vUnion.entero vale 0x%x\n", vUnion.entero);
	//printf("El valor del byte 2 de vUnion.entero es: 0x%x\n", vUnion.car[2]);;  // sustituir ??? por la xpresión que calcula el byte 2 de vUnion.entero 
	int i;
	for (i = 0; i < sizeof(vUnion); i++) {
		printf("El valor del byte %i de vUnion.entero es: 0x%x\n", i, 
			//Haciendo casting con unsigned char represento solo el byte que necesito.
			(unsigned char)vUnion.car[i]);  // sustituir ??? por la xpresión que calcula el byte 2 de vUnion.entero 
	}

	//3.11 Cuidado con memcmp
	tEstructura_t var3 = { 100, 1 };
	int comparacion = memcmp(&var1, &var2, sizeof(tEstructura_t));
	printf("resultado de comparar var1 y var2: %d\n", comparacion);
	comparacion = memcmp(&var1, &var3, sizeof(tEstructura_t));
	printf("resultado de comparar var1 y var3: %d\n", comparacion);

	ss::Dbg dbg(true);
	dbg.CronoInicio();
	Sleep(1200); // Espera 1.2 segundos
	dbg.CronoFin();
	dbg.Print("Tiempo transcurrido: %.1f segundos\n",dbg.CronoSegs); //%.1f para que imprima un decimal

	path ruta(argv[0]);  // NO comentar esta línea
	// <- Hasta aquí ejercicio 3.1

	//Print para cerrar el programa
	printf("\nPor favor, pulse la tecla ENTRAR para terminar ...\n");
	(void)getchar();  // printf y getchar=> necesitan #include <stdio.h>
	return 0;
}
