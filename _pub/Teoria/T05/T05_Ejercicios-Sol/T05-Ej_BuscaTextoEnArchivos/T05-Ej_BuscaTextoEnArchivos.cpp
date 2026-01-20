#include "T05-Ej_BuscaTextoEnArchivos.h"
#include <iomanip>

size_t CalculaBytesEnArchivos(vector<path> listaArchivos, char* ruta);
size_t CalculaBytesEnArchivosConVariosHilos(vector<path> listaArchivos, char* ruta, int nroHilos);
static void BuscaTextoEnArchivos(vector<path> listaArchivos, path dirBusqueda, char* textoABuscar, size_t bytesTotal);

int main(int argc, char* argv[], char* envp[])
{

	ss::Dbg dbg(true);

	dbg.CheckError(argc < 2, 1, "Falta el nombre del directorio");
	auto rutaDir = argv[1];

	auto archivos = dbg.ArchivosEnDirectorio(rutaDir);
	auto bytes= CalculaBytesEnArchivos(archivos, rutaDir);

	// Busca texto en directorio SSRoot ($(AAComm)..)
	path dir(rutaDir);
	BuscaTextoEnArchivos(archivos, dir, (char*)"TocaAsync", bytes);

	dbg.CheckError(0 == MessageBoxA(NULL, "Programa terminado", "Fin", MB_OK)
		, "Al ejecutar MessageBoxA");
	
	return 0;
}


static size_t CalculaBytesEnArchivos(vector<path> listaArchivos, char * ruta)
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
	cout << "    Calculado en: " << miDgb.CronoSegs << " segs por " << __FUNCTION__ << "\n";
	return bytes;
}
vector<path> encontrados;
vector<int> nroVeces;

void soloBusca(vector<path> listaArchivos, char* textoABuscar, 
	ss::Dbg miDgb, size_t &bytesAcumulados)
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

void BuscaTextoEnArchivos(vector<path> listaArchivos, path dirBusqueda, char* textoABuscar, size_t bytesTotal)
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



