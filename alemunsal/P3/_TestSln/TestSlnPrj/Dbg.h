#pragma once
#include <stdint.h>
#include <vector>
#include <Windows.h>
#include <boost/filesystem.hpp>

using namespace std;
using namespace boost::filesystem;

namespace ss {
	class Dbg
	{
	private:	// Opcional, por defecto todo es privado
		int64_t _ticsPorSegundoDelTimerDelPC;
		int64_t _ticsAntes = 0;
		bool _cronoIniciado = false;
		bool LanzaProceso(const char* comando, HANDLE &hProceso);
		string* SPrintf(char const* const formatString, va_list listaArgumentos);

	public:
		Dbg(bool salidaPorPantalla = false, 
			bool salidaPorDepuracion = true);
		~Dbg();
		void CronoInicio();
		void CronoFin();
		double CronoSegs;
		int Print(char const* const formatString, ...);
		bool SalidaDepuracion; // Si es true, se envía la salida a la ventana de depuración
		bool SalidaPantalla; // Si es true, se envía la salida a la consola
		// Si es true, se envía los mensajes una ventana MessageBox de Windows
		// Si false, se envian por la consola.
		bool MensajesErrorPorMsgBox; 
		vector<path> ArchivosEnDirectorio(const char* rutaDir, bool imprimir= false);
		void MsgError(char const* const formatString, ...);

		int CompruebaSolucion(const char* uvus, int nroPractica, const char* visualStudioExe, bool modoTest= false);
	};

} // Fin namespace
