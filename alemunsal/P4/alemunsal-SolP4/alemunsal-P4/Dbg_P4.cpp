#include "Dbg_P4.h"
#include <stdio.h>
#include <stdarg.h>
#include <iostream>
#include <fstream>

#define TAM_BUFFER_DbgPrint 1024
// Definiciones asociadas a la clase 
namespace ss {
	Dbg::Dbg(bool salidaPorPantalla, bool salidaPorDepuracion)
	{
		SalidaDepuracion = salidaPorDepuracion;
		SalidaPantalla = salidaPorPantalla;
		MensajesErrorPorMsgBox = false;
		// Paso 1: Obtiene la frecuencia del timer del PC en tics/segundo usando QueryPerformanceFrequency
		//       Esta frecuencia depende del hardware del PC y no cambia durante la ejecuci�n del programa
		LARGE_INTEGER frequencia;
		if (QueryPerformanceFrequency(&frequencia))
		{
			_ticsPorSegundoDelTimerDelPC = frequencia.QuadPart;
			CronoSegs = -1.0; // Un n�mero negativo indica que no se ha iniciado el cron�metro.
		}
		else
		{
			Print("Error al ejecutar QueryPerformanceCounter en " __FUNCTION__);
		}
	}

	Dbg::~Dbg()
	{
	}

	// Esta es una funci�n con par�metros variables, como printf. 
	// Ver N3- https://learn.microsoft.com/es-es/cpp/cpp/functions-with-variable-argument-lists-cpp?view=msvc-170
	int Dbg::Print(char const* const formatString, ...)
	{
		va_list args;
		va_start(args, formatString);
		auto aImprimir = SPrintf(formatString, args);
		va_end(args);
		if (SalidaDepuracion)
			OutputDebugStringA(aImprimir->c_str()); // Imprime en la ventana de salida de depuraci�n
		if (SalidaPantalla)
			printf("%s", aImprimir->c_str()); // Imprime en la consola de salida

		return aImprimir->length(); // Devuelve el n�mero de caracteres escritos (como printf)
	}
	string* Dbg::SPrintf(char const* const formatString, va_list listaArgumentos)
	{
		char buffer[TAM_BUFFER_DbgPrint];
		int ret = vsnprintf(buffer, sizeof(buffer) - 1, formatString, listaArgumentos);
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
			OutputDebugStringA(aImprimir->c_str()); // Imprime en la ventana de salida de depuraci�n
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
		// y le resta el valor guardado en el paso 2 para obtener el n�mero de tics transcurridos.
		// Divide este n�mero por la frecuencia del timer del PC para obtener el n�mero de segundos transcurridos.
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
	// Esto se usa a partir del ejercicio 3.14

	vector<path> Dbg::ArchivosEnDirectorio(const char* nombreDir, bool imprimir)
	{
		vector<path> res;
		vector<path> subDirectorios;
		auto ruta = path(nombreDir);
		/*if (!exists(ruta))
		{
			Print("El directorio %s no existe\n", nombreDir);
		}
		else if (!is_directory(ruta))
		{
			Print("La ruta %s no es un directorio\n", nombreDir);
		}*/
		if (CheckError(!exists(ruta), "El directorio no existe\n")
			|| CheckError(!is_directory(ruta), "El directorio no existe\n")){}

		else {
			if (imprimir)
				printf("Archivos en el directorio %s:\n", nombreDir);
			for (auto x : directory_iterator(ruta)) {
				if (imprimir)
				{
					if (x.is_directory()) {
						cout << x.path().filename() << "  (Directorio)\n";
						//subDirectorios.push_back(x.path());

					}
					else {
						cout << x.path().filename() << '\n';
					}
				}
				if (x.is_directory()) {
					auto nuevo = ArchivosEnDirectorio(x.path().string().c_str(), imprimir);
					res.insert(res.end(), nuevo.begin(), nuevo.end());
				}
				else {
					res.push_back(x.path());
				}
			}
		}
		//llamamos recursivamente a archivos en directorio y le vamos pasando los subdirectorios
		return res;

		

	}

	bool Dbg::CheckError(bool condicionError, const char* mensajeError) {

		if (condicionError) {
			DWORD errNum = GetLastError();
			if (errNum == 0) {
				MsgError("%s\n  ---> %s", mensajeError);
			}
			else {
				MessageBeep(MB_ICONERROR);

				const int tamMsg = 300;
				CHAR lpvSysMsg[tamMsg];
				// Pasa código de error de Windows a mensaje
				DWORD eMsgLen = FormatMessageA(FORMAT_MESSAGE_FROM_SYSTEM,
					NULL, errNum, 0, lpvSysMsg, sizeof(lpvSysMsg), NULL);
				if (eMsgLen > 0)
				{
					MsgError("%s\n  ---> %s", mensajeError, lpvSysMsg);
				}
				else
				{
					MsgError("%s\n  ---> Ultimo número de error: %d", mensajeError, lpvSysMsg);
				}
			}
		}
		return condicionError;
	}

	bool Dbg::CheckError(bool condicionError, int exitCode, const char* mensajeError) {
		
		if (condicionError) {
			if(exitCode != 0) {
				cabeceraError = (char*)"ERROR: El programa terminará";
				MensajesErrorPorMsgBox = true;
			}
			CheckError(true, mensajeError);
			if (exitCode != 0)
				ExitProcess(exitCode);
		}
		return condicionError;
	}

	// Método BuscaDatoEnArchivo, de la clase Dbg
// devuelve el número de veces que se encuentra el bloque a buscar
// dentro de un archivo. También modifica incrementa bytesPorAhora con 
// el tamaño del archivo. 
	int Dbg::BuscaDatoEnArchivo(char* block, size_t blockSize, const char* fileName,
		size_t & bytesPorAhora, int tamBuffer) {
		// Abre archivo
		ifstream   file (fileName, std::ios::binary);
		int res = 0;
		if (!file.is_open()) {
			// No se pudo abrir el archivo.
			return -1;
		}
		char* buffer = new char[tamBuffer];
		int idxBusqueda = 0;
		while (file.read(buffer, tamBuffer)) {
			
			size_t bytesRead = file.gcount();
			bytesPorAhora += bytesRead;
			
			for (size_t i = 0; i < bytesRead; i++) {
				if (buffer[i] == block[idxBusqueda]) {
					idxBusqueda++;
					if (idxBusqueda == blockSize) {
						res++;
						idxBusqueda = 0;
					}
				}
				else {
					idxBusqueda = 0;
				}
			}

		}
		delete[] buffer;  // delete aplicado a matriz.
		file.close();
		return res;
	}

	

	
} // Fin namespace