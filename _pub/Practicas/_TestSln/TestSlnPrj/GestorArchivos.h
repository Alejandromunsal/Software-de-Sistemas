#pragma once

#include <stdint.h>
#include <vector>
#include <Windows.h>
#include <boost/filesystem.hpp>

#include "Dbg.h"

using namespace std;
using namespace boost::filesystem;

namespace ss {
	class GestorArchivos
	{
	private:	// Opcional, por defecto todo es privado
		Dbg miDbg;
	public:
		GestorArchivos(Dbg * pdbg);
		GestorArchivos();
		~GestorArchivos();

		vector<path> ArchivosEnDirectorio(const char* nombreDir, bool imprimir);
		path* BuscaArchivo(const char* nombreDir, const char* nombreArchivo);
	};

} // Fin namespace