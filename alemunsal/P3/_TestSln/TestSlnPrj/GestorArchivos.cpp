
#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include "GestorArchivos.h"
#include "Dbg.h"
using namespace ss;

// Si no encuentra el archivo, devuelve nullptr
path * GestorArchivos::BuscaArchivo(const char* directorioDondeSeBusca, const char * nombreArchivo)
{
	path* res = nullptr; 


	vector<path> subDirectorios;
	path ruta = path(directorioDondeSeBusca);
	if (!exists(ruta))
	{
		miDbg.Print("El directorio %s no existe\n", directorioDondeSeBusca);
	}
	else if (!is_directory(ruta))
	{
		miDbg.Print("La ruta %s no es un directorio\n", directorioDondeSeBusca);
	}
	else 
	{	// Existe y es un directorio: mira si alguno es el archivo que buscamos
		for (auto x : directory_iterator(ruta)) {
			
			//printf("%s: \n", x.path().filename().string());
			printf("%s: \n", x.path().filename().string().c_str());

			bool compare = CompareStringA(LOCALE_SYSTEM_DEFAULT, LINGUISTIC_IGNORECASE,
				x.path().filename().string().c_str(), x.path().filename().string().length(),
				nombreArchivo, ((string)nombreArchivo).length()) == CSTR_EQUAL;
			// Comprueba si es el que estamos buscando
			if (!x.is_directory() && compare)
			{
				res = new path(x.path()); // Devuelve la ruta del archivo/dir
				break;
			}
			else if (x.is_directory())
			{
				// Si es un subdirectorio, lo guarda 
				//    para seguir buscando
				ArchivosEnDirectorio(x.path().string().c_str(), true);

				subDirectorios.push_back(x.path());

			}
		}
		if (res == nullptr)
		{
			// No se ha encontrado el archivo en este directorio. 
			//  Se busca en cada subdirectorio del directorio actual.
			for (auto x : subDirectorios)
			{
				// Llamada recursiva. 
				res = BuscaArchivo(x.string().c_str(), nombreArchivo);
				if (res != nullptr)
					break;  // Encontrado: Paramos la búsqueda.
			}
		}
	}
	return res;
}

vector<path> GestorArchivos::ArchivosEnDirectorio(const char* nombreDir, bool imprimir)
{
	vector<path> res;

	auto ruta = path(nombreDir);
	if (!exists(ruta))
	{
		miDbg.Print("El directorio %s no existe\n", nombreDir);
	}
	else if (!is_directory(ruta))
	{
		miDbg.Print("La ruta %s no es un directorio\n", nombreDir);
	}
	else {
		if (imprimir)
			printf("Archivos en el directorio %s:\n", nombreDir);
		for (auto x : directory_iterator(ruta)) {
			if (imprimir)
			{
				if (x.is_directory())
					cout << x.path().filename() << "  (Directorio)\n";
				else
					cout << x.path().filename() << '\n';
			}
			res.push_back(x.path());
		}
	}
	return res;
}

ss::GestorArchivos::GestorArchivos(Dbg * punteroAObjetoDbg)
{
	miDbg = punteroAObjetoDbg;
}

GestorArchivos::GestorArchivos()
{
}

GestorArchivos::~GestorArchivos()
{
}
