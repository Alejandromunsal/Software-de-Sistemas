// Declaración de la clase ss::Dbg
#include "Dbg.h"
#include <cstdarg>
#include <windows.h>
#include <iostream>


using namespace std;

#define TAM_BUFFER_DbgPrint 1024

// Definiciones asociadas a la clase Dbg
namespace ss {
	Dbg::Dbg()
	{
	}

	Dbg::~Dbg()
	{
	}

	bool Dbg::SalidaDepuracion = true;
	bool Dbg::SalidaPantalla = true;

	// Esta es una función con parámetros variables, como printf.
	// Ver N3- https://learn.microsoft.com/es-es/cpp/cpp/functions-with-variable-argument-lists-cpp?view=msvc-170
	int Dbg::Print(char const* const formatString, ...)
	{
		char buffer[TAM_BUFFER_DbgPrint];
		va_list args;
		va_start(args, formatString);
		int ret = vsnprintf(buffer, sizeof(buffer), formatString, args);
		if (ret >= 0 && ret < sizeof(buffer))
		{
			if (Dbg::SalidaDepuracion) {
				OutputDebugStringA(buffer); // Imprime en la ventana de salida de depuración
			}
			if (Dbg::SalidaPantalla) {
				cout << buffer << endl;
			}
		}
		va_end(args);
		return ret;
	}

} // Fin namespace