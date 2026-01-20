// alemunsal-P5.cpp : Este archivo contiene la función "main". La ejecución del programa comienza y termina ahí.
//

// Uso de _CRT_SECURE_NO_WARNINGS. Ver https://t.ly/aZuv  
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>
#include "Dbg_P5.h"

using namespace ss;
Dbg dbg(true);

// puntos de entrada de los hilos
#define NRO_INCREMENTOS 10000
#define NRO_HILOS 100
static int contador = 0;

//Creamos elemento de sincronizacion
//CRITICAL_SECTION cs;
//HANDLE hEvento;
//HANDLE hSemaforo;



//void HiloNoReentranteSimple(int nroHilo, HANDLE objSinc) {
//
//	// <- Inicio CriticalSection
//	//EnterCriticalSection(&cs);
//
//	// <- Inicio Mutex
//	//dbg.CheckError(0 != WaitForSingleObject(objSinc, INFINITE), 1, "Error en el bloqueo");
//
//	// <- Inicio Evento
//	dbg.CheckError(0 != WaitForSingleObject(hEvento, INFINITE), 1, "Error en el bloqueo");
// 
//		for (int i = 0; i < NRO_INCREMENTOS; i++) {
//		contador += nroHilo + 1;
//		contador -= nroHilo + 1;
//		Sleep(0);  // No espera nada, solo fuerza más cambios de contexto
//	}
//
//	// <-- Salida Evento
//	dbg.CheckError(FALSE == SetEvent(hEvento), 1, "No se pudo desbloquear el objeto");
//	
//	// <-- Salida Mutex
//	//ReleaseMutex(objSinc);
//
//	// <-- Salida CriticalSection
//	//LeaveCriticalSection(&cs);
//}
void HiloNoReentranteNoTanSimple(int nroHilo, HANDLE actual, HANDLE siguiente) {
	// código de hilonoreentrantenotansimple
	// <- inicio
	//WaitForSingleObject(objSinc, INFINITE);//falta comprobar error
	//entercriticalsection(&cs);

	// <- Inicio Evento
	actual = siguiente;

	//dbg.CheckError(0 != WaitForSingleObject(siguiente, INFINITE), 1, "Error en el bloqueo");
	//dbg.CheckError(FALSE == PulseEvent(actual), 1, "No se pudo desbloquear el objeto");


	// <-- Inicia Semaforo
	//dbg.CheckError(0 != WaitForSingleObject(hSemaforo, INFINITE), 1, "Error en el bloqueo");

	printf("\n");
	for (int i = 0; i < nroHilo; i++)
		printf(" ");
	printf("Hilo %i iniciado >>", nroHilo);
	for (int i = 0; i < nroHilo; i++)
		printf(" ");
	printf("<< Hilo %i finalizado\n", nroHilo);
	// <-- Salida Semaforo
	//dbg.CheckError(FALSE == ReleaseSemaphore(hSemaforo, 1, NULL), 1, "No se pudo desbloquear el objeto");

	// <-- Salida Evento

	dbg.CheckError(FALSE == SetEvent(siguiente), 1, "No se pudo desbloquear el objeto");

	//dbg.CheckError(FALSE == PulseEvent(actual), 1, "No se pudo desbloquear el objeto");

	// <-- salida
	//leavecriticalsection(&cs);
	//ReleaseMutex(objSinc);
}


int main(int argc, char* argv[], char* envp[])
{
	// Necesario para imprimir caracteres específicos del español
	setlocale(LC_ALL, "Spanish"); // Necesita #include <locale.h>
	//->aquí va el código inicial de la práctica

	Dbg dbg(true);
	vector<thread> hilos(NRO_HILOS);
	contador = 0;

	//Inicio de la seccion critica
	//InitializeCriticalSection(&cs);
	//
	//Crea Mutex
	//HANDLE winMutex;
	//winMutex = CreateMutexA(NULL, FALSE, NULL); //Diferencia entre CriticalSection y Mutex 
	//dbg.CheckError(NULL == winMutex, 1, "No se pudo crear objeto de sincronizacion");
	//
	// Inicializa Evento
	//hEvento = CreateEvent(NULL, FALSE, TRUE, NULL); // Reset automatico, inicialmente abierto
	//dbg.CheckError(hEvento == NULL, 1, "No se pudo crear el objeto de sincronización");
	//
	//for (int i = 0; i < NRO_HILOS; i++) {
	//	HiloNoReentranteSimple(i, hEvento);
	//}
	//dbg.Print("Contador vale: %d (cálculo secuencial)\n", contador);
	//contador = 0;
	//for (int i = 0; i < NRO_HILOS; i++) {
	//	hilos[i] = thread(HiloNoReentranteSimple, i, hEvento);
	//	dbg.CheckError(hilos[i].native_handle() == NULL, "No se pudo crear el hilo");
	//}
	//for (int i = 0; i < NRO_HILOS; i++)
	//	hilos[i].join();
	//dbg.Print("Contador vale: %d (cálculo con hilos)\n", contador);
	//
	//Cierra la seccion critica
	//DeleteCriticalSection(&cs);
	//
	//Cierra Mutex
	//CloseHandle(winMutex);
	//
	//Mutex
	//HANDLE winMutex;
	//winMutex = CreateMutexA(NULL, FALSE, NULL); //Diferencia entre CriticalSection y Mutex 
	//dbg.CheckError(NULL == winMutex, 1, "No se pudo crear objeto de sincronizacion");
	//Inicio de la seccion critica
	//InitializeCriticalSection(&cs);

	// Inicializa Evento
	//hEvento = CreateEvent(NULL, FALSE, TRUE, NULL); // Reset automatico, inicialmente abierto
	//dbg.CheckError(hEvento == NULL, 1, "No se pudo crear el objeto de sincronización");
	
	// Inicializa semaforo
	//hSemaforo = CreateSemaphore(NULL, 1, 1, NULL); // Reset automatico, inicialmente abierto
	//dbg.CheckError(hSemaforo == NULL, 1, "No se pudo crear el objeto de sincronización");

	//dbg.Print("\nEjecución secuencial HiloNoReentranteNoTanSimple\n");
	//for (int i = 0; i < NRO_HILOS; i++)
	//	HiloNoReentranteNoTanSimple(i, hSemaforo);
	//dbg.Print("\nEjecución con hilos HiloNoReentranteNoTanSimple\n");
	//for (int i = 0; i < NRO_HILOS; i++) {
	//	hilos[i] = thread(HiloNoReentranteNoTanSimple, i, hSemaforo);
	//	dbg.CheckError(hilos[i].native_handle() == NULL, "No se pudo crear el hilo");
	//}
	//for (int i = 0; i < NRO_HILOS; i++) {
	//	hilos[i].join();
	//}
	HANDLE actual, siguiente;
	actual = CreateEventA(NULL, FALSE, TRUE, NULL);
	dbg.CheckError(NULL == actual, 1, "Error al crear evento");
	

	dbg.Print("\nEjecución con hilos HiloNoReentranteNoTanSimple\n");
	for (int i = 0; i < NRO_HILOS; i++) {
		siguiente = CreateEventA(NULL, FALSE, FALSE, NULL);

		hilos[i] = thread(HiloNoReentranteNoTanSimple, i, actual, siguiente);
		dbg.CheckError(hilos[i].native_handle() == NULL, "No se pudo crear el hilo");
		dbg.CheckError(0 != WaitForSingleObject(siguiente, INFINITE), 1, "Error en el bloqueo");

		//dbg.CheckError(FALSE == SetEvent(actual), 1, "No se pudo desbloquear el objeto");


	}

	for (int i = 0; i < NRO_HILOS; i++)
		hilos[i].join();


	//Cierra la seccion critica
	//CloseHandle(winMutex);
	//DeleteCriticalSection(&cs);


	printf("\nPor favor, pulse la tecla ENTRAR para terminar ...\n");
	(void)getchar();  // printf y getchar=> necesitan #include <stdio.h>
	return 0;
}