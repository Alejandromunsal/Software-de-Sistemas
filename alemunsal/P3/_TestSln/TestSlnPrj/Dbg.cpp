#include <iostream>
#include "Dbg.h"
#include "GestorArchivos.h"



#define TAM_BUFFER_DbgPrint 1024
// Definiciones asociadas a la clase 
namespace ss {
	Dbg::Dbg(bool salidaPorPantalla, bool salidaPorDepuracion)
	{
		SalidaDepuracion = salidaPorDepuracion;
		SalidaPantalla = salidaPorPantalla;
		MensajesErrorPorMsgBox = false; // Por defecto, no se muestra una ventana MessageBox

		// Paso 1: Obtiene la frecuencia del timer del PC en tics/segundo usando QueryPerformanceFrequency
		//       Esta frecuencia depende del hardware del PC y no cambia durante la ejecución del programa
		LARGE_INTEGER frequencia;
		if (QueryPerformanceFrequency(&frequencia))
		{
			_ticsPorSegundoDelTimerDelPC = frequencia.QuadPart;
			CronoSegs = -1.0; // Un número negativo indica que no se ha iniciado el cronómetro.
		}
		else
		{
			Print("Error al ejecutar QueryPerformanceCounter en " __FUNCTION__);
		}
	}

	Dbg::~Dbg()
	{
	}

	// Esta es una función con parámetros variables, como printf. 
	// Ver N3- https://learn.microsoft.com/es-es/cpp/cpp/functions-with-variable-argument-lists-cpp?view=msvc-170
	int Dbg::Print(char const* const formatString, ...)
	{
		va_list args;
		va_start(args, formatString);
		auto aImprimir = SPrintf(formatString, args);
		va_end(args);

		if (SalidaDepuracion)
			OutputDebugStringA(aImprimir->c_str()); // Imprime en la ventana de salida de depuración
		if (SalidaPantalla)
			printf("%s", aImprimir->c_str()); // Imprime en la consola de salida

		return aImprimir->length(); // Devuelve el número de caracteres escritos (como printf)
	}
	string * Dbg::SPrintf(char const* const formatString, va_list listaArgumentos)
	{
		char buffer[TAM_BUFFER_DbgPrint];
		int ret = vsnprintf(buffer, sizeof(buffer)-1, formatString, listaArgumentos);
		buffer[sizeof(buffer) - 1] = '\0'; // Asegura que la cadena termina en '\0'
		return new string(buffer);
	}

	void Dbg::MsgError(char const* const formatString, ...)
	{
		va_list args;
		va_start(args, formatString);
		auto aImprimir = SPrintf(formatString, args);
		va_end(args);

		if (SalidaPantalla)
			printf("%s", aImprimir->c_str()); // Imprime en la consola de salida
		if (SalidaDepuracion)
			OutputDebugStringA(aImprimir->c_str()); // Imprime en la ventana de salida de depuración
		if (MensajesErrorPorMsgBox)
		{
			MessageBoxA(NULL, aImprimir->c_str(), "Error", MB_OK);
		}
	}

#pragma region Medicion de tiempo

	void Dbg::CronoInicio()
	{
		// Paso 2: guarda el valor actual del timer del PC en tics usando QueryPerformanceCounter 
		LARGE_INTEGER ticks;
		if (QueryPerformanceCounter(&ticks))
		{
			_ticsAntes = ticks.QuadPart;
		}
		else
		{
			Print("Error al ejecutar QueryPerformanceCounter en " __FUNCTION__);
		}
	}

	void Dbg::CronoFin()
	{
		// Paso 3: Obtiene el valor actual del timer del PC en tics usando QueryPerformanceCounter
		// y le resta el valor guardado en el paso 2 para obtener el número de tics transcurridos.
		// Divide este número por la frecuencia del timer del PC para obtener el número de segundos transcurridos.
		int64_t ahora;
		LARGE_INTEGER ticks;
		if (QueryPerformanceCounter(&ticks))
		{
			ahora = ticks.QuadPart;
			CronoSegs = ((double)ahora - _ticsAntes) / _ticsPorSegundoDelTimerDelPC;
		}
		else
		{
			Print("Error al ejecutar QueryPerformanceCounter en " __FUNCTION__);
		}
	}

#pragma endregion Medicion de tiempo


	// Devuelve 0 si la solución se compiló correctamente
	int Dbg::CompruebaSolucion(const char* uvus, int nroPractica, const char* visualStudioExe, bool modoTest)
	{
		// Los mensajes de error se muestran con MessageBox
		this->MensajesErrorPorMsgBox = true;

		// Construye el nombre de la solución, tal como se especifica en el 
		//   anexo D de   "...\SS-PUB\Practicas\SS-020-Pr-Anexos.docx"
		char nombreSolucion[200]; //Solucionamos que no podemos escribir en char * nombreSolucion = ""; porque esta reservado(solo lectura) y el tamaño no corresponde
		snprintf(nombreSolucion, sizeof(nombreSolucion), "%s-SolP%d.sln", uvus, nroPractica);
		// Construye la ruta del directorio de búsqueda
		char AACommValor[200]; //char * AACommValor = "";
		char* nombreVar = (char* )"AAComm";
		DWORD encontrada = GetEnvironmentVariableA(nombreVar, AACommValor, sizeof(AACommValor));
		if (encontrada!=0)
		{
			// Construye ruta de búsqueda
			char rutaBusqueda[200]; //char* rutaBusqueda = "";
			if (modoTest)
			{
				// el directorio de búsqueda es ...\_pub\Practicas
				snprintf(rutaBusqueda, sizeof(rutaBusqueda), "%s..\\Practicas",
					AACommValor);
			}
			else
			{
				// el directorio de búsqueda es ...SSRoot\uvus (...\_pub\..\uvus=
				snprintf(rutaBusqueda, sizeof(rutaBusqueda), "%s..\\..\\%s",
					AACommValor, uvus);
			}
			Print("Ruta búsqueda: %s\n", rutaBusqueda);
			// Comprueba si existe el fichero
			GestorArchivos gArchivos(this);
			auto rutaArchivo = gArchivos.BuscaArchivo(rutaBusqueda, nombreSolucion);

			if (rutaArchivo == nullptr)
			{
				MsgError("No se encontro el archivo %s en %s\n", nombreSolucion, rutaBusqueda);
			}
			else
			{
				// lanza el proceso de Visual Studio
				char comando[400]; //char* comando = "";
				// Lanza el comando MSBuild.exe, que construye el proyecto de Visual Studio
				snprintf(comando, sizeof(comando), 
					"\"%s\\MSBuild.exe\" \"%s\"  -t:Rebuild -p:Configuration=Debug " 	,// -v:m 
					visualStudioExe, rutaArchivo->string().c_str());
				Print("Comando: %s\n", comando);
				HANDLE hProceso;
				DWORD exitCode;
				if (LanzaProceso(comando, hProceso)) {					
					
					
					//Bloquea hasta que termine el programa lanzado
					WaitForSingleObject(hProceso, INFINITE);
					// Terminó: obtiene el código de salida
					GetExitCodeProcess(hProceso, &exitCode);
					//GetExitCodeProcess: Si la función se realiza correctamente, el valor devuelto es distinto de 0.
					if (exitCode != 0)
					{
						MsgError("Compilación incorrecta en la solución %s (%d)\n", rutaArchivo->string().c_str(), exitCode);
					}
					else
					{
						Print("Compilación correcta de %s\n", rutaArchivo->string().c_str());
					}
				}
			}
		}
		else 
		{
			MsgError("No se pudo obtener el valor la variable de entorno AAComm (%d)\n", GetLastError());
			return -1;
		}
	}

	bool Dbg::LanzaProceso(const char* comando, HANDLE& hProceso)
	{
		// Estructuras para lanzar un proceso
		STARTUPINFOA si;
		ZeroMemory(&si, sizeof(si));  // Valores por defecto
		
		// Estructura con información sobre el proceso que se va a lanzar
		PROCESS_INFORMATION pi;
		// valores por defecto
		si.cb = sizeof(si);
		ZeroMemory(&pi, sizeof(pi));

		// Lanza el proceso
		if (!CreateProcessA(NULL, (LPSTR)comando, NULL, NULL, FALSE, 0, NULL, NULL, &si, &pi))
		{
			Print("Fallo en CreateProcess (%d)\n", GetLastError());
			return false;
		}
		hProceso = pi.hProcess; // Devuelve el handle del proceso
		return true;
	}


} // Fin namespace