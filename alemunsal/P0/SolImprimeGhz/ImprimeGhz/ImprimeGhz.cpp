#include <iostream>
#include <conio.h>
#include <stdint.h>
#include <intrin.h>
#include <Windows.h>

using namespace std;


int main(void) {
	int64_t antes, ahora;
	int64_t VelocidadCPUGhz;

	antes = __rdtsc(); // Leo el valor del contador RDTSC y lo guardo
	Sleep(1000); // Espero un segundo
	ahora = __rdtsc();// Leo el valor del contador ahora

	// Resto el valor e imprimo el resultado. Es la velocidad en Hz.
	VelocidadCPUGhz = (ahora - antes);
	cout << "La frecuencia en GHz es:" << VelocidadCPUGhz;

	cout << endl << "Por favor, pulse una tecla para terminar ...";
	_getch();	// lo más parecido es cin.get(), pero no funciona igual
	return 0;
}


