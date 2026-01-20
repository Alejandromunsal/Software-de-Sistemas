// alemunsal-P4.cpp : Este archivo contiene la función "main". La ejecución del programa comienza y termina ahí.
//
// Uso de _CRT_SECURE_NO_WARNINGS. Ver https://t.ly/aZuv  
#define _CRT_SECURE_NO_WARNINGS

#include "Dbg_P4.h"
#include <iostream>

using namespace ss;

size_t CalculaBytesEnArchivos(vector<path> listaArchivos, char* ruta);
size_t CalculaBytesEnArchivosConVariosHilos(vector<path> listaArchivos, char* ruta, int nroHilos);
static void BuscaTextoEnArchivos(vector<path> listaArchivos, path dirBusqueda, char* textoABuscar, size_t bytesTotal);

static size_t CalculaBytesEnArchivos(vector<path> listaArchivos, char* ruta)
{
	Dbg miDgb(true); 
	std::cout.imbue(std::locale(""));
	miDgb.CronoInicio();

	size_t bytes = 0;
	for (int i = 0; i < listaArchivos.size(); i++) {
		bytes += file_size(listaArchivos[i]);
	}

	miDgb.CronoFin();
	cout << listaArchivos.size() << " Archivos en el directorio " << ruta << "\n   ";
	cout << bytes << " bytes.\n";
	cout << "    Calculado en: " << miDgb.CronoSegs << " segs por " << __FUNCTION__ << " \n\n";
	return bytes;
}
// punto de entrada del hilo. 
static void CalculaTamGrupoArchivos(vector<path> listaArchivos, size_t & tamAcumulado, int nroHilo, int nroHilos)
{
	size_t parcial = 0;
	for (int i = nroHilo; i < listaArchivos.size(); i += nroHilos) {
		parcial += file_size(listaArchivos[i]);
	}
	tamAcumulado += parcial;
	
}

static size_t CalculaBytesEnArchivosConVariosHilos(vector<path> listaArchivos, char* ruta, int nroHilos)
{
	Dbg miDgb(true); std::cout.imbue(std::locale(""));
	miDgb.CronoInicio();
	size_t tamAcumulado = 0;
	thread* hilos = new thread[nroHilos];
	for (int i = 0; i < nroHilos; i++)
	{
		hilos[i] = thread(CalculaTamGrupoArchivos, listaArchivos, std::ref(tamAcumulado), i, nroHilos);
		miDgb.CheckError(hilos[i].native_handle() == NULL, "No se pudo crear hilo");
	}
	for (int i = 0; i < nroHilos; i++) {
		hilos[i].join();
	}
	

	miDgb.CronoFin();
	cout << listaArchivos.size() << " Archivos en el directorio " << ruta << "\n   ";
	cout << tamAcumulado << " bytes.\n";
	cout << "    Calculado en: " << miDgb.CronoSegs << " segs por " << __FUNCTION__ << " (" << nroHilos << ") hilos. \n\n";
	return tamAcumulado;
}



static void BuscaTextoEnArchivos(vector<path> listaArchivos, path dirBusqueda, char * textoABuscar, size_t bytes){
	Dbg miDgb(true); std::cout.imbue(std::locale(""));

	// Código parcial de la función BuscaTextoEnArchivos
	miDgb.CronoInicio();
	cout << std::fixed << setprecision(2);// Formato floats con 2 decimales. 
	char marcasAvance[] = "-\\|/"; // Para animación simple
	unsigned int idxMarca = 0;
	
	vector<int> nroVeces;
	vector<path> encontrados;
	size_t bytesAcumulados = 0;
	miDgb.Print("\nBuscando texto \"%s\" en directorio %s \n",
		textoABuscar, dirBusqueda.lexically_normal().string().c_str());

	for (auto x : listaArchivos) {
		int ocurrencias = miDgb.BuscaDatoEnArchivo(textoABuscar, strlen(textoABuscar),
			x.string().c_str(), bytesAcumulados);
		if (ocurrencias > 0) {
			nroVeces.push_back(ocurrencias);
			encontrados.push_back(x);
		}
		// Muestra el avance del proceso
		if (bytes > 0) {
			miDgb.Print("\r%.02f %%     %c         ", (double)bytesAcumulados * 100 / bytes,
				marcasAvance[idxMarca++ % (sizeof(marcasAvance) - 1)]);
		}
	}

	if (encontrados.size() > 0) {
		miDgb.Print("\nEncontrado en:\n");
		for (int i = 0; i < encontrados.size(); i++) {
			miDgb.Print("(%d)  %s\n ", nroVeces[i], encontrados[i].lexically_normal().string().c_str());
		}
	}
	else {
		miDgb.Print("\n     No se encontro en ningun archivo\n");
	}

	miDgb.CronoFin();
	cout << listaArchivos.size() << " Archivos en el directorio " << dirBusqueda.lexically_normal() << "\n   ";
	cout << bytes << " bytes.\n";
	cout << "    Calculado en: " << miDgb.CronoSegs << " segs por " << __FUNCTION__ << "\n";

}
vector<path> encontrados;
vector<int> nroVeces;

void soloBusca(vector<path> listaArchivos, char* textoABuscar,
	ss::Dbg miDgb, size_t& bytesAcumulados)
{
	for (auto x : listaArchivos) {

		int ocurrencias = miDgb.BuscaDatoEnArchivo(textoABuscar, strlen(textoABuscar),
			x.string().c_str(), bytesAcumulados);
		if (ocurrencias > 0) {
			nroVeces.push_back(ocurrencias);
			encontrados.push_back(x);
		}
	}
}

void BuscaTextoEnArchivosConVariosHilos(vector<path> listaArchivos, path dirBusqueda, char* textoABuscar, size_t bytesTotal)
{
	ss::Dbg miDgb(true);
	cout.imbue(std::locale(""));
	encontrados.clear();
	nroVeces.clear();

	miDgb.CronoInicio();
	cout << std::fixed << setprecision(2);// Formato floats con 2 decimales. Necesita <iomanip>
	char marcasAvance[] = "-\\|/"; // Para animación simple
	unsigned int idxMarca = 0;
	size_t bytesAcumulados = 0;
	miDgb.Print("\nBuscando texto \"%s\" en directorio %s \n",
		textoABuscar, dirBusqueda.lexically_normal().string().c_str());
	auto hilo = thread(soloBusca, listaArchivos, textoABuscar, miDgb, std::ref(bytesAcumulados));
	miDgb.CheckError(hilo.native_handle() == NULL, "Lo del hilo, no pudo ser...");

	if (bytesTotal > 0) {
		do {
			miDgb.Print("\r%.02f %%     %c         ", (double)bytesAcumulados * 100 / bytesTotal,
				marcasAvance[idxMarca++ % (sizeof(marcasAvance) - 1)]);
		} while (WaitForSingleObject(hilo.native_handle(), 100) != 0);
	}
	hilo.detach(); // Indica al objeto thread que no mantenga información sobre el hilo. 
	// Cuando lanzamos un hilo, debemos llamar a join() o detach() en algún momento antes del destructor 
	if (encontrados.size() > 0) {
		miDgb.Print("\nEncontrado en:\n");
		for (int i = 0; i < encontrados.size(); i++) {
			miDgb.Print("(%d)  %s\n ", nroVeces[i], encontrados[i].lexically_normal().string().c_str());
		}
	}
	else {
		miDgb.Print("\n     No se encontro en ningun archivo\n");
	}

	miDgb.CronoFin();
	cout << listaArchivos.size() << " Archivos en el directorio " << dirBusqueda.lexically_normal() << "\n   ";
	cout << bytesTotal << " bytes.\n";
	cout << "    Calculado en: " << miDgb.CronoSegs << " segs por " << __FUNCTION__ << "\n";
}

int main(int argc, char* argv[], char* envp[])
{
	// Necesario para imprimir caracteres específicos del español
	setlocale(LC_ALL, "Spanish"); // Necesita #include <locale.h>


	ss::Dbg dbg(true);

	/*if (argc < 2)
	{
		dbg.MsgError("Falta el nombre del directorio");
		return 1;
	}*/
	//argc = 1;
	dbg.CheckError(argc < 2, 1, "Falta el nombre del directorio");
	auto rutaDir = argv[1];
	cout << "Calculando tamaño del directorio: " << rutaDir << "...\n\n";
	auto archivos = dbg.ArchivosEnDirectorio(rutaDir);
	auto bytes = CalculaBytesEnArchivos(archivos, rutaDir);
	for (int i = 1; i < 12; i++) {
		bytes = CalculaBytesEnArchivosConVariosHilos(archivos, rutaDir, i);
	}
	BuscaTextoEnArchivos(archivos, rutaDir, (char*)"TocaAsync", bytes);
	BuscaTextoEnArchivosConVariosHilos(archivos, rutaDir, (char*)"TocaAsync", bytes);

	//char AACommValor[200];
	//char* nombreVar = (char*)"AAComm";
	//DWORD encontrada = GetEnvironmentVariableA(nombreVar, AACommValor, sizeof(AACommValor));
	//
	//if (encontrada != 0){
	//	char rutaDir[400];
	//	snprintf(rutaDir, sizeof(rutaDir), "%s",
	//		AACommValor);
	//	cout << "Calculando tamaño del directorio: " << rutaDir << "...\n\n";
	//}
	dbg.CheckError(0 == MessageBoxA(NULL, "Programa terminado", "Fin", MB_OK), "Al ejecutar MessageBoxA");
	/*if (resMsgBox == 0)  // <<-- Debe ejecutar correctamente hasta aquí. 
	{
		const char* mensaje = "Al ejecutar MessageBoxA";

		DWORD errNum = GetLastError();
		const int tamMsg = 300;
		CHAR lpvSysMsg[tamMsg];
		// Pasa código de error de Windows a mensaje
		DWORD eMsgLen = FormatMessageA(FORMAT_MESSAGE_FROM_SYSTEM,
			NULL, errNum, 0, lpvSysMsg, sizeof(lpvSysMsg), NULL);
		if (eMsgLen > 0)
		{
			dbg.MsgError("%s\n  ---> %s", mensaje, lpvSysMsg);
		}
		else
		{
			dbg.MsgError("%s\n  ---> Ultimo número de error: %d", mensaje, lpvSysMsg);
		}
	}*/
	(void)getchar();
	return 0;
	// Borrar el resto de main

}

// Ejecutar programa: Ctrl + F5 o menú Depurar > Iniciar sin depurar
// Depurar programa: F5 o menú Depurar > Iniciar depuración

// Sugerencias para primeros pasos: 1. Use la ventana del Explorador de soluciones para agregar y administrar archivos
//   2. Use la ventana de Team Explorer para conectar con el control de código fuente
//   3. Use la ventana de salida para ver la salida de compilación y otros mensajes
//   4. Use la ventana Lista de errores para ver los errores
//   5. Vaya a Proyecto > Agregar nuevo elemento para crear nuevos archivos de código, o a Proyecto > Agregar elemento existente para agregar archivos de código existentes al proyecto
//   6. En el futuro, para volver a abrir este proyecto, vaya a Archivo > Abrir > Proyecto y seleccione el archivo .sln
